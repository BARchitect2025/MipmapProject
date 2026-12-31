#include "SDL3/SDL_main.h"

#include "engine.h"

int main(int argc, char* argv[]) {
    Engine engine;
    if (!engine.init()) {
        return -1;
    }

    engine.run();

    return 0;
}
