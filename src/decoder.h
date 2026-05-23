#ifndef DECODER_H
#define DECODER_H

#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>

typedef struct {
    AVCodecContext* codec_ctx;
    AVFrame* frame;
} Decoder;

Decoder* decoder_create(AVCodecParameters* codec_params);
int decoder_decode_packet(Decoder* decoder, AVPacket* packet, AVFrame** out_frame);
void decoder_destroy(Decoder* decoder);

#endif
