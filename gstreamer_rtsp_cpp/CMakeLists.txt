cmake_minimum_required(VERSION 3.10)

project(gstreamer_rtsp_cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(GSTREAMER REQUIRED
    gstreamer-1.0
)

add_executable(
    rtsp_stream
    main.cpp
)

target_include_directories(
    rtsp_stream
    PRIVATE
    ${GSTREAMER_INCLUDE_DIRS}
)

target_link_directories(
    rtsp_stream
    PRIVATE
    ${GSTREAMER_LIBRARY_DIRS}
)

target_link_libraries(
    rtsp_stream
    ${GSTREAMER_LIBRARIES}
)

target_compile_options(
    rtsp_stream
    PRIVATE
    ${GSTREAMER_CFLAGS_OTHER}
)
