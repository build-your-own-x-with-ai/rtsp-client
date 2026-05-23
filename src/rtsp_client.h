#ifndef RTSP_CLIENT_H
#define RTSP_CLIENT_H

#include <libavformat/avformat.h>

typedef struct {
    AVFormatContext* format_ctx;
    int video_stream_index;
    AVStream* video_stream;
    char* url;
} RTSPClient;

RTSPClient* rtsp_client_create(const char* url);
int rtsp_client_connect(RTSPClient* client);
int rtsp_client_read_packet(RTSPClient* client, AVPacket* packet);
void rtsp_client_destroy(RTSPClient* client);

#endif
