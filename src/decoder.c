#include "decoder.h"
#include "utils.h"
#include <stdlib.h>

Decoder* decoder_create(AVCodecParameters* codec_params) {
    if (!codec_params) {
        log_error("Invalid codec parameters");
        return NULL;
    }

    Decoder* decoder = (Decoder*)malloc(sizeof(Decoder));
    if (!decoder) {
        log_error("Failed to allocate Decoder");
        return NULL;
    }

    const AVCodec* codec = avcodec_find_decoder(codec_params->codec_id);
    if (!codec) {
        log_error("Codec not found: %s", avcodec_get_name(codec_params->codec_id));
        free(decoder);
        return NULL;
    }

    decoder->codec_ctx = avcodec_alloc_context3(codec);
    if (!decoder->codec_ctx) {
        log_error("Failed to allocate codec context");
        free(decoder);
        return NULL;
    }

    int ret = avcodec_parameters_to_context(decoder->codec_ctx, codec_params);
    if (ret < 0) {
        log_av_error("Failed to copy codec parameters", ret);
        avcodec_free_context(&decoder->codec_ctx);
        free(decoder);
        return NULL;
    }

    ret = avcodec_open2(decoder->codec_ctx, codec, NULL);
    if (ret < 0) {
        log_av_error("Failed to open codec", ret);
        avcodec_free_context(&decoder->codec_ctx);
        free(decoder);
        return NULL;
    }

    decoder->frame = av_frame_alloc();
    if (!decoder->frame) {
        log_error("Failed to allocate frame");
        avcodec_free_context(&decoder->codec_ctx);
        free(decoder);
        return NULL;
    }

    log_info("Decoder initialized for codec: %s", codec->name);

    return decoder;
}

int decoder_decode_packet(Decoder* decoder, AVPacket* packet, AVFrame** out_frame) {
    if (!decoder || !decoder->codec_ctx) {
        return -1;
    }

    int ret = avcodec_send_packet(decoder->codec_ctx, packet);
    if (ret < 0) {
        log_av_error("Error sending packet to decoder", ret);
        return ret;
    }

    ret = avcodec_receive_frame(decoder->codec_ctx, decoder->frame);
    if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
        return ret;
    } else if (ret < 0) {
        log_av_error("Error receiving frame from decoder", ret);
        return ret;
    }

    *out_frame = decoder->frame;
    return 0;
}

void decoder_destroy(Decoder* decoder) {
    if (!decoder) {
        return;
    }

    if (decoder->frame) {
        av_frame_free(&decoder->frame);
    }

    if (decoder->codec_ctx) {
        avcodec_free_context(&decoder->codec_ctx);
    }

    free(decoder);
}
