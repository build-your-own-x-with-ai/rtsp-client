#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libavformat/avformat.h>
#include "rtsp_client.h"
#include "decoder.h"
#include "renderer.h"
#include "utils.h"
#include "packet_logger.h"
#include "rtsp_interceptor.h"

static void print_usage(const char* program_name) {
    printf("Usage: %s [OPTIONS] [RTSP_URL]\n", program_name);
    printf("\nOptions:\n");
    printf("  --tcp             Use TCP transport (default: UDP)\n");
    printf("  --verbose         Enable verbose logging\n");
    printf("  --log FILE        Enable packet logging to FILE\n");
    printf("  --capture FILE    Save binary packet capture to FILE\n");
    printf("  --help            Show this help message\n");
    printf("\nDefault URL: rtsp://192.168.1.254/xxx.mov\n");
    printf("\nControls:\n");
    printf("  ESC or Q          Quit\n");
    printf("\nExample:\n");
    printf("  %s --tcp --capture capture.bin rtsp://127.0.0.1:8554/stream\n", program_name);
    printf("  %s --tcp --log packets.log --capture capture.bin rtsp://127.0.0.1:8554/stream\n", program_name);
}

int main(int argc, char* argv[]) {
    const char* rtsp_url = "rtsp://192.168.1.254/xxx.mov";
    const char* log_file = NULL;
    const char* capture_file = NULL;
    int use_tcp = 0;
    int verbose = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--tcp") == 0) {
            use_tcp = 1;
        } else if (strcmp(argv[i], "--verbose") == 0) {
            verbose = 1;
        } else if (strcmp(argv[i], "--log") == 0 && i + 1 < argc) {
            log_file = argv[++i];
        } else if (strcmp(argv[i], "--capture") == 0 && i + 1 < argc) {
            capture_file = argv[++i];
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (argv[i][0] != '-') {
            rtsp_url = argv[i];
        } else {
            log_error("Unknown option: %s", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    // 初始化数据包日志
    if (log_file) {
        packet_logger_init(log_file);
    }

    // 初始化二进制捕获
    if (capture_file) {
        packet_logger_init_capture(capture_file);
        // 启用 RTSP 拦截器来捕获 RTSP 协议消息
        rtsp_interceptor_enable();
    }

    log_info("RTSP Client starting...");
    log_info("URL: %s", rtsp_url);
    log_info("Transport: %s", use_tcp ? "TCP" : "UDP");

    RTSPClient* client = rtsp_client_create(rtsp_url);
    if (!client) {
        log_error("Failed to create RTSP client");
        return 1;
    }

    if (rtsp_client_connect(client) < 0) {
        log_error("Failed to connect to RTSP stream");
        rtsp_client_destroy(client);
        return 1;
    }

    Decoder* decoder = decoder_create(client->video_stream->codecpar);
    if (!decoder) {
        log_error("Failed to create decoder");
        rtsp_client_destroy(client);
        return 1;
    }

    Renderer* renderer = renderer_create(
        "RTSP Client",
        client->video_stream->codecpar->width,
        client->video_stream->codecpar->height
    );
    if (!renderer) {
        log_error("Failed to create renderer");
        decoder_destroy(decoder);
        rtsp_client_destroy(client);
        return 1;
    }

    log_info("Starting playback... Press ESC or Q to quit");

    AVPacket* packet = av_packet_alloc();
    if (!packet) {
        log_error("Failed to allocate packet");
        renderer_destroy(renderer);
        decoder_destroy(decoder);
        rtsp_client_destroy(client);
        return 1;
    }

    int running = 1;
    int frame_count = 0;

    while (running) {
        if (renderer_handle_events(renderer)) {
            log_info("Quit requested by user");
            running = 0;
            break;
        }

        int ret = rtsp_client_read_packet(client, packet);
        if (ret < 0) {
            if (ret == AVERROR_EOF) {
                log_info("End of stream");
            } else {
                log_av_error("Error reading packet", ret);
            }
            running = 0;
            break;
        }

        // 记录 RTP 数据包（如果启用了日志或捕获）
        if ((log_file || capture_file) && packet->data && packet->size > 0) {
            packet_logger_rtp_packet(packet->data, packet->size, packet->stream_index);
        }

        AVFrame* frame = NULL;
        ret = decoder_decode_packet(decoder, packet, &frame);

        if (ret == 0 && frame) {
            ret = renderer_display_frame(renderer, frame);
            if (ret < 0) {
                log_error("Failed to display frame");
            } else {
                frame_count++;
                if (verbose && frame_count % 100 == 0) {
                    log_debug("Frames displayed: %d", frame_count);
                }
            }
            av_frame_unref(frame);
        } else if (ret != AVERROR(EAGAIN)) {
            if (ret < 0) {
                log_av_error("Error decoding packet", ret);
            }
        }

        av_packet_unref(packet);
    }

    log_info("Total frames displayed: %d", frame_count);
    log_info("Cleaning up...");

    // 禁用 RTSP 拦截器
    if (capture_file) {
        rtsp_interceptor_disable();
    }

    // 记录最终统计信息
    if (log_file || capture_file) {
        packet_logger_stats(frame_count, 0, 0);
        packet_logger_close();
    }

    av_packet_free(&packet);
    renderer_destroy(renderer);
    decoder_destroy(decoder);
    rtsp_client_destroy(client);

    log_info("RTSP Client stopped");

    return 0;
}
