# GStreamer RTSP Video Streaming on NVIDIA Jetson Orin Nano 4GB

## Project Overview

This project demonstrates how to stream live video from an IP Camera using the RTSP protocol and GStreamer on NVIDIA Jetson Orin Nano 4GB.

The application receives an H.265 encoded RTSP stream from the IP camera, decodes it using the NVIDIA hardware decoder, and displays the live video with minimum latency.

---

## Features

- RTSP Video Streaming
- H.265 (HEVC) Video Support
- NVIDIA Hardware Decoder (nvv4l2decoder)
- Low Latency Streaming
- C++ Application using GStreamer
- Hardware Accelerated Video Rendering
- Ubuntu 22.04 / JetPack Support

---

## Hardware

- NVIDIA Jetson Orin Nano 4GB
- IP Camera (RTSP Supported)
- Ethernet Network

---

## Software

- Ubuntu
- GStreamer 1.24+
- CMake
- GCC/G++

---

## Project Structure

```
gstreamer_rtsp_cpp/
│
├── CMakeLists.txt
├── README.md
├── build/
└── main.cpp
```

---

## RTSP Stream

Example RTSP URL

```
rtsp://username:password@camera_ip:554/cam/realmonitor?channel=1&subtype=0
```

Example

```
rtsp://admin:password@172.16.0.157:554/cam/realmonitor?channel=1&subtype=0
```

---

## Install Dependencies

```bash
sudo apt update

sudo apt install \
gstreamer1.0-tools \
gstreamer1.0-plugins-base \
gstreamer1.0-plugins-good \
gstreamer1.0-plugins-bad \
gstreamer1.0-plugins-ugly \
gstreamer1.0-libav \
libgstreamer1.0-dev \
libgstreamer-plugins-base1.0-dev \
cmake \
build-essential
```

---

## Verify Installation

Check GStreamer

```bash
gst-launch-1.0 --version
```

Check RTSP Plugin

```bash
gst-inspect-1.0 rtspsrc
```

Check NVIDIA Decoder

```bash
gst-inspect-1.0 nvv4l2decoder
```

---

## Build Project

```bash
mkdir build

cd build

cmake ..

make
```

---

## Run Application

```bash
./rtsp_stream
```

---

# GStreamer Pipeline

## Software Decoder

```bash
gst-launch-1.0 \
rtspsrc location="rtsp://admin:password@172.16.0.157:554/cam/realmonitor?channel=1&subtype=0" \
latency=100 \
! rtph265depay \
! h265parse \
! avdec_h265 \
! videoconvert \
! autovideosink
```

---

## NVIDIA Hardware Decoder

```bash
gst-launch-1.0 \
rtspsrc location="rtsp://admin:password@172.16.0.157:554/cam/realmonitor?channel=1&subtype=0" \
protocols=udp \
latency=0 \
! rtph265depay \
! h265parse \
! nvv4l2decoder \
! nvvidconv \
! nv3dsink sync=false
```

---

## Pipeline Explanation

```
IP Camera
      │
      ▼
RTSP Source
      │
      ▼
H265 RTP Packets
      │
      ▼
rtph265depay
      │
      ▼
h265parse
      │
      ▼
nvv4l2decoder
      │
      ▼
nvvidconv
      │
      ▼
nv3dsink
```

---

## GStreamer Elements

### rtspsrc

Receives RTSP stream from IP Camera.

---

### rtph265depay

Removes RTP headers and extracts H.265 video.

---

### h265parse

Parses H.265 bitstream before decoding.

---

### nvv4l2decoder

NVIDIA Hardware H.265 Decoder.

---

### nvvidconv

Converts NVIDIA memory buffers to display format.

---

### nv3dsink

Displays the video using NVIDIA accelerated rendering.

---

## Low Latency Tips

Use

```
latency=0
```

Enable UDP

```
protocols=udp
```

Disable synchronization

```
sync=false
```

Use NVIDIA Hardware Decoder

```
nvv4l2decoder
```

Use NVIDIA Display Sink

```
nv3dsink
```

Use Camera Sub Stream

```
subtype=1
```

instead of

```
subtype=0
```

---

## Verify Hardware Decoder

Run

```bash
tegrastats
```

During streaming, CPU usage should remain low while video is decoded by NVIDIA hardware.

---

## Useful Commands

List NVIDIA Plugins

```bash
gst-inspect-1.0 | grep nv
```

Check Decoder

```bash
gst-inspect-1.0 nvv4l2decoder
```

Check RTSP Plugin

```bash
gst-inspect-1.0 rtspsrc
```

Check H265 Depayloader

```bash
gst-inspect-1.0 rtph265depay
```

Check H265 Parser

```bash
gst-inspect-1.0 h265parse
```

---

## Future Improvements

- Automatic RTSP Reconnection
- Dynamic Pad Linking
- OpenCV Integration
- Video Recording
- AI Object Detection
- Multi-Camera Streaming
- FPS Counter
- Snapshot Capture
- WebRTC Streaming
- RTSP Server Implementation

---

## Author

**Name:** Naveen Balu

Embedded Linux Developer

NVIDIA Jetson | GStreamer | C++ | RTSP | OpenCV | Embedded Linux
