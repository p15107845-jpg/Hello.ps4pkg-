#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <pad.h>
#include <userservice.h>
#include <kernel.h>

#define SCREEN_W 1280
#define SCREEN_H 720

static const int palette[5][3] = {
    {40, 40, 60},   {60, 120, 220}, {60, 180, 120},
    {230, 160, 40}, {200, 60, 60},
};

int main(void) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) return 1;

    SDL_Window *win = SDL_CreateWindow("Hello PS4",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    if (!win) return 2;

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) return 3;

    sceUserServiceInitialize(NULL);
    int32_t user_id = -1;
    sceUserServiceGetInitialUser(&user_id);
    int32_t pad_handle = -1;
    ScePadOpenParam pad_param = {0};
    pad_handle = scePadOpen(user_id, SCE_PAD_PORT_TYPE_STANDARD, 0, &pad_param);

    int color_index = 0, running = 1;
    ScePadData data;
    memset(&data, 0, sizeof(data));

    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = 0;
        }
        if (pad_handle > 0 && scePadRead(pad_handle, &data, 1) == 1) {
            if (data.buttons & SCE_PAD_BUTTON_CROSS) {
                color_index = (color_index + 1) % 5;
                SDL_Delay(200);
            }
            if (data.buttons & SCE_PAD_BUTTON_OPTIONS) running = 0;
        }
        SDL_SetRenderDrawColor(ren, palette[color_index][0],
            palette[color_index][1], palette[color_index][2], 255);
        SDL_RenderClear(ren);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    if (pad_handle > 0) scePadClose(pad_handle);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    sceKernelExitProcess(0);
    return 0;
}
