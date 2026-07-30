#include <gst/gst.h>
#include <gst/app/app.h>
#include <gst/video/video.h>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

static int frame_count = 0;

static GstFlowReturn on_new_sample(GstAppSink *appsink, gpointer user_data)
{
    GstSample *sample = gst_app_sink_pull_sample(appsink);
    if (!sample) return GST_FLOW_ERROR;

    GstBuffer *buffer = gst_sample_get_buffer(sample);
    GstCaps *caps = gst_sample_get_caps(sample);

    GstVideoInfo vinfo;
    gst_video_info_init(&vinfo);
    if (!gst_video_info_from_caps(&vinfo, caps))
    {
        gst_sample_unref(sample);
        return GST_FLOW_ERROR;
    }

    GstVideoFrame vframe;
    if (!gst_video_frame_map(&vframe, &vinfo, buffer, GST_MAP_READ))
    {
        gst_sample_unref(sample);
        return GST_FLOW_ERROR;
    }

    cv::Mat frame(vinfo.height, vinfo.width, CV_8UC3,
                  vframe.data[0], vframe.info.stride[0]);

    // Process every 2nd frame for performance
    frame_count++;
    if (frame_count % 2 == 0)
    {
        static cv::HOGDescriptor hog(
            cv::HOGDescriptor::getDefaultPeopleDetector());
        std::vector<cv::Rect> detections;
        hog.detectMultiScale(frame, detections, 0,
                             cv::Size(8, 8), cv::Size(32, 32),
                             1.05, 2);

        for (const auto &rect : detections)
        {
            cv::rectangle(frame, rect, cv::Scalar(0, 255, 0), 2);
        }

        std::string text = "People: " + std::to_string(detections.size());
        cv::putText(frame, text, cv::Point(30, 60),
                    cv::FONT_HERSHEY_SIMPLEX, 1.5,
                    cv::Scalar(0, 255, 0), 3);
    }

    cv::imshow("People Detection Monitor", frame);
    cv::waitKey(1);

    gst_video_frame_unmap(&vframe);
    gst_sample_unref(sample);
    return GST_FLOW_OK;
}

int main(int argc, char *argv[])
{
    gst_init(&argc, &argv);

    const char *rtsp_url =
        "rtsp://admin:L295679D@172.16.0.157:554/cam/realmonitor?channel=1&subtype=0";

    std::string pipeline_desc =
        "rtspsrc location=\"" + std::string(rtsp_url) +
        "\" latency=0 ! "
        "rtph265depay ! h265parse ! nvv4l2decoder ! "
        "nvvidconv ! video/x-raw,format=BGRx ! videoconvert ! "
        "appsink name=mysink";

    GError *error = nullptr;
    GstElement *pipeline = gst_parse_launch(pipeline_desc.c_str(), &error);
    if (!pipeline)
    {
        std::cerr << "Failed to create pipeline"
                  << (error ? ": " + std::string(error->message) : "")
                  << std::endl;
        if (error) g_error_free(error);
        return -1;
    }

    GstElement *appsink = gst_bin_get_by_name(GST_BIN(pipeline), "mysink");
    gst_app_sink_set_emit_signals(GST_APP_SINK(appsink), FALSE);
    gst_app_sink_set_drop(GST_APP_SINK(appsink), TRUE);
    gst_app_sink_set_max_buffers(GST_APP_SINK(appsink), 2);

    GstCaps *app_caps = gst_caps_new_simple("video/x-raw",
        "format", G_TYPE_STRING, "BGR", NULL);
    gst_app_sink_set_caps(GST_APP_SINK(appsink), app_caps);
    gst_caps_unref(app_caps);

    GstAppSinkCallbacks callbacks{};
    callbacks.new_sample = on_new_sample;
    gst_app_sink_set_callbacks(GST_APP_SINK(appsink), &callbacks, nullptr, nullptr);
    gst_object_unref(appsink);

    std::cout << "Starting RTSP stream with people counting..." << std::endl;
    gst_element_set_state(pipeline, GST_STATE_PLAYING);

    cv::namedWindow("People Detection Monitor", cv::WINDOW_NORMAL);
    cv::resizeWindow("People Detection Monitor", 1280, 720);

    GstBus *bus = gst_element_get_bus(pipeline);
    GstMessage *msg = gst_bus_timed_pop_filtered(
        bus, GST_CLOCK_TIME_NONE,
        static_cast<GstMessageType>(
            GST_MESSAGE_ERROR | GST_MESSAGE_EOS));

    if (msg)
    {
        switch (GST_MESSAGE_TYPE(msg))
        {
            case GST_MESSAGE_ERROR:
            {
                GError *err;
                gchar *debug;
                gst_message_parse_error(msg, &err, &debug);
                std::cerr << "Error: " << err->message << std::endl;
                if (debug) std::cerr << "Debug: " << debug << std::endl;
                g_error_free(err);
                g_free(debug);
                break;
            }
            case GST_MESSAGE_EOS:
                std::cout << "End of stream." << std::endl;
                break;
            default:
                break;
        }
        gst_message_unref(msg);
    }

    gst_element_set_state(pipeline, GST_STATE_NULL);
    gst_object_unref(bus);
    gst_object_unref(pipeline);
    cv::destroyAllWindows();
    return 0;
}
