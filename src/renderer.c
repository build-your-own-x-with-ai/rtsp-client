#include "renderer.h"
#include "utils.h"
#include <stdlib.h>

Renderer* renderer_create(const char* title, int width, int height) {
    Renderer* renderer = (Renderer*)malloc(sizeof(Renderer));
    if (!renderer) {
        log_error("Failed to allocate Renderer");
        return NULL;
    }

    renderer->width = width;
    renderer->height = height;
    renderer->window = NULL;
    renderer->renderer = NULL;
    renderer->texture = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        log_error("Failed to initialize SDL: %s", SDL_GetError());
        free(renderer);
        return NULL;
    }

    renderer->window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (!renderer->window) {
        log_error("Failed to create window: %s", SDL_GetError());
        SDL_Quit();
        free(renderer);
        return NULL;
    }

    renderer->renderer = SDL_CreateRenderer(
        renderer->window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer->renderer) {
        log_error("Failed to create renderer: %s", SDL_GetError());
        SDL_DestroyWindow(renderer->window);
        SDL_Quit();
        free(renderer);
        return NULL;
    }

    renderer->texture = SDL_CreateTexture(
        renderer->renderer,
        SDL_PIXELFORMAT_IYUV,
        SDL_TEXTUREACCESS_STREAMING,
        width, height
    );

    if (!renderer->texture) {
        log_error("Failed to create texture: %s", SDL_GetError());
        SDL_DestroyRenderer(renderer->renderer);
        SDL_DestroyWindow(renderer->window);
        SDL_Quit();
        free(renderer);
        return NULL;
    }

    log_info("Renderer initialized: %dx%d", width, height);

    return renderer;
}

int renderer_display_frame(Renderer* renderer, AVFrame* frame) {
    if (!renderer || !frame) {
        return -1;
    }

    int ret = SDL_UpdateYUVTexture(
        renderer->texture,
        NULL,
        frame->data[0], frame->linesize[0],
        frame->data[1], frame->linesize[1],
        frame->data[2], frame->linesize[2]
    );

    if (ret < 0) {
        log_error("Failed to update texture: %s", SDL_GetError());
        return -1;
    }

    SDL_RenderClear(renderer->renderer);
    SDL_RenderCopy(renderer->renderer, renderer->texture, NULL, NULL);
    SDL_RenderPresent(renderer->renderer);

    return 0;
}

int renderer_handle_events(Renderer* renderer) {
    (void)renderer;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            return 1;
        }
        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE || event.key.keysym.sym == SDLK_q) {
                return 1;
            }
            if (event.key.keysym.sym == SDLK_F1) {
                const char *help_text =
                    "RTSP Client - 使用说明\n\n"
                    "【功能】\n"
                    "• 连接 RTSP 摄像头或服务器\n"
                    "• 实时解码和显示视频流\n"
                    "• 保存 RTSP 会话到 .bin 文件\n\n"
                    "【使用方法】\n"
                    "命令行：\n"
                    "  ./rtsp_client [选项] <rtsp_url>\n\n"
                    "选项：\n"
                    "  --tcp          使用 TCP 传输（默认 UDP）\n"
                    "  --verbose      显示详细日志\n"
                    "  --save <file>  保存会话到文件\n\n"
                    "示例：\n"
                    "  ./rtsp_client rtsp://192.168.1.254/stream\n"
                    "  ./rtsp_client --tcp rtsp://camera/live\n"
                    "  ./rtsp_client --save capture.bin rtsp://...\n\n"
                    "【快捷键】\n"
                    "• F1: 显示此帮助\n"
                    "• ESC / Q: 退出播放\n\n"
                    "【输出文件】\n"
                    "保存的 .bin 文件包含：\n"
                    "• 完整的 RTSP 协议交互\n"
                    "• 所有 RTP 媒体数据包\n"
                    "• 精确的时间戳信息\n"
                    "可用 rtsp_analyzer 工具分析";

                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,
                                        "RTSP Client - Help",
                                        help_text,
                                        renderer->window);
                return 0;
            }
        }
    }
    return 0;
}

void renderer_destroy(Renderer* renderer) {
    if (!renderer) {
        return;
    }

    if (renderer->texture) {
        SDL_DestroyTexture(renderer->texture);
    }

    if (renderer->renderer) {
        SDL_DestroyRenderer(renderer->renderer);
    }

    if (renderer->window) {
        SDL_DestroyWindow(renderer->window);
    }

    SDL_Quit();
    free(renderer);
}
