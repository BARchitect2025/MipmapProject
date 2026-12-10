#include <print>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main() {
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_SetAppMetadata("Mipmap Game", "0.0.0", "com.barchitect.mipmapgame");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::println("SDL could not initialize: {}", SDL_GetError());
        return 0;
    }

    if (!SDL_CreateWindowAndRenderer("Window", 800, 600, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        std::print("Couldn't create window/renderer: {}", SDL_GetError());
        return 0;
    }

    SDL_FRect r = {100, 100, 100, 100};

    bool running = true;

    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        const double now = ((double)SDL_GetTicks()) / 1000.0;

        SDL_SetRenderDrawColor(renderer, SDL_sin(now) * 100.0, SDL_cos(now) * 100.0, 55, 255);

        SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    return 0;
}