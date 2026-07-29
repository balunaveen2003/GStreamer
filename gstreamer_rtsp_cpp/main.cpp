#include <gst/gst.h>
#include <iostream>

int main(int argc, char *argv[])
{
    GstElement *pipeline;
    GError *error = nullptr;

    gst_init(&argc, &argv);

    const char *rtsp_url =
        "rtsp://admin:L295679D@172.16.0.157:554/cam/realmonitor?channel=1&subtype=0";

    std::string pipeline_description =
        "rtspsrc location=\"" + std::string(rtsp_url) +
        "\" latency=0 ! "
	"rtph265depay ! "
	" h265parse !"
        "nvv4l2decoder ! "
        "nvvidconv ! "
        "nv3dsink sync=false";

    pipeline = gst_parse_launch(
        pipeline_description.c_str(),
        &error
    );

    if (!pipeline)
    {
        std::cerr << "Failed to create pipeline\n";

        if (error)
        {
            std::cerr << "Error: "
                      << error->message
                      << std::endl;

            g_error_free(error);
        }

        return -1;
    }

    std::cout << "Starting RTSP stream..." << std::endl;

    gst_element_set_state(
        pipeline,
        GST_STATE_PLAYING
    );

    std::cout << "Streaming video..." << std::endl;
    std::cout << "Press Ctrl+C to stop." << std::endl;

    GstBus *bus = gst_element_get_bus(pipeline);

    GstMessage *message;

    message = gst_bus_timed_pop_filtered(
        bus,
        GST_CLOCK_TIME_NONE,
        static_cast<GstMessageType>(
            GST_MESSAGE_ERROR |
            GST_MESSAGE_EOS
        )
    );

    if (message != nullptr)
    {
        switch (GST_MESSAGE_TYPE(message))
        {
            case GST_MESSAGE_ERROR:
            {
                GError *err;
                gchar *debug_info;

                gst_message_parse_error(
                    message,
                    &err,
                    &debug_info
                );

                std::cerr << "Error: "
                          << err->message
                          << std::endl;

                if (debug_info)
                {
                    std::cerr << "Debug: "
                              << debug_info
                              << std::endl;
                }

                g_error_free(err);
                g_free(debug_info);

                break;
            }

            case GST_MESSAGE_EOS:
                std::cout
                    << "End of stream."
                    << std::endl;

                break;

            default:
                break;
        }

        gst_message_unref(message);
    }

    gst_element_set_state(
        pipeline,
        GST_STATE_NULL
    );

    gst_object_unref(bus);
    gst_object_unref(pipeline);

    return 0;
}
