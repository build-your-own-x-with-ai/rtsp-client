#include "rtsp_client.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

RTSPClient* rtsp_client_create(const char* url) {
    RTSPClient* client = (RTSPClient*)malloc(sizeof(RTSPClient));
    if (!client) {
        log_error("Failed to allocate RTSPClient");
        return NULL;
    }

    size_t url_len = strlen(url) + 1;
    client->url = (char*)malloc(url_len);
    if (!client->url) {
        log_error("Failed to allocate URL string");
        free(client);
        return NULL;
    }
    memcpy(client->url, url, url_len);

    client->format_ctx = avformat_alloc_context();
    if (!client->format_ctx) {
        log_error("Failed to allocate AVFormatContext");
        free(client->url);
        free(client);
        return NULL;
    }

    client->video_stream_index = -1;
    client->video_stream = NULL;

    return client;
}

int rtsp_client_connect(RTSPClient* client) {
    if (!client || !client->format_ctx) {
        log_error("Invalid RTSPClient");
        return -1;
    }

    AVDictionary* opts = NULL;
    av_dict_set(&opts, "rtsp_transport", "tcp", 0);
    av_dict_set(&opts, "max_delay", "500000", 0);

    log_info("Connecting to RTSP stream: %s", client->url);

    int ret = avformat_open_input(&client->format_ctx, client->url, NULL, &opts);
    av_dict_free(&opts);

    if (ret < 0) {
        log_av_error("Failed to open RTSP stream", ret);
        return ret;
    }

    log_info("Retrieving stream information...");
    ret = avformat_find_stream_info(client->format_ctx, NULL);
    if (ret < 0) {
        log_av_error("Failed to find stream info", ret);
        return ret;
    }

    for (unsigned int i = 0; i < client->format_ctx->nb_streams; i++) {
        if (client->format_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            client->video_stream_index = i;
            client->video_stream = client->format_ctx->streams[i];
            break;
        }
    }

    if (client->video_stream_index == -1) {
        log_error("No video stream found");
        return -1;
    }

    log_info("Video stream found at index %d", client->video_stream_index);
    log_info("Codec: %s, Resolution: %dx%d",
             avcodec_get_name(client->video_stream->codecpar->codec_id),
             client->video_stream->codecpar->width,
             client->video_stream->codecpar->height);

    return 0;
}

int rtsp_client_read_packet(RTSPClient* client, AVPacket* packet) {
    if (!client || !client->format_ctx) {
        return -1;
    }

    int ret = av_read_frame(client->format_ctx, packet);
    if (ret < 0) {
        return ret;
    }

    if (packet->stream_index != client->video_stream_index) {
        av_packet_unref(packet);
        return rtsp_client_read_packet(client, packet);
    }

    return 0;
}

void rtsp_client_destroy(RTSPClient* client) {
    if (!client) {
        return;
    }

    if (client->format_ctx) {
        avformat_close_input(&client->format_ctx);
    }

    if (client->url) {
        free(client->url);
    }

    free(client);
}
