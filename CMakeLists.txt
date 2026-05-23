cmake_minimum_required(VERSION 3.10)
project(rtsp_client C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBAV REQUIRED libavformat libavcodec libavutil libswscale)
pkg_check_modules(SDL2 REQUIRED sdl2)

include_directories(${LIBAV_INCLUDE_DIRS} ${SDL2_INCLUDE_DIRS})

add_executable(rtsp_client
    src/main.c
    src/rtsp_client.c
    src/decoder.c
    src/renderer.c
    src/utils.c
    src/packet_logger.c
)

target_link_libraries(rtsp_client
    ${LIBAV_LIBRARIES}
    ${SDL2_LIBRARIES}
    m
)
