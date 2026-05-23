#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <libavutil/frame.h>

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    int width;
    int height;
} Renderer;

Renderer* renderer_create(const char* title, int width, int height);
int renderer_display_frame(Renderer* renderer, AVFrame* frame);
int renderer_handle_events(Renderer* renderer);
void renderer_destroy(Renderer* renderer);

#endif
