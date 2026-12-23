#include "glaze/glaze.hpp"
#include "SDL3/SDL_log.h"

#include "level.h"

Level loadLevel(const std::string &file_name) {
    LevelData level_data {};
    std::string buffer;

    auto ec = glz::read_file_json(level_data, file_name, buffer);
    if (ec) {
        SDL_Log("Failed to load level: %s", glz::format_error(ec, buffer).c_str());
        return {{}, {}};
    }

    SDL_Log("X: %f", level_data.draw_data[0].x);
    SDL_Log("Y: %f", level_data.draw_data[0].y);
    SDL_Log("W: %f", level_data.draw_data[0].w);
    SDL_Log("H: %f", level_data.draw_data[0].h);
    SDL_Log("U: %f", level_data.draw_data[0].u);
    SDL_Log("V: %f", level_data.draw_data[0].v);
    SDL_Log("T_W: %f", level_data.draw_data[0].tex_w);
    SDL_Log("T_H: %f", level_data.draw_data[0].tex_h);
    SDL_Log("R: %d", level_data.draw_data[0].r);
    SDL_Log("G: %d", level_data.draw_data[0].g);
    SDL_Log("B: %d", level_data.draw_data[0].b);
    SDL_Log("Tex ID: %d", level_data.draw_data[0].tex_id);

    Level level;
    
    for (const Box &b: level_data.colliders) {
        level.collision_map.addCollider(b);
    }

    level.draw_data = level_data.draw_data;

    SDL_Log("X: %f", level.draw_data[0].x);
    SDL_Log("Y: %f", level.draw_data[0].y);
    SDL_Log("W: %f", level.draw_data[0].w);
    SDL_Log("H: %f", level.draw_data[0].h);
    SDL_Log("U: %f", level.draw_data[0].u);
    SDL_Log("V: %f", level.draw_data[0].v);
    SDL_Log("T_W: %f", level.draw_data[0].tex_w);
    SDL_Log("T_H: %f", level.draw_data[0].tex_h);
    SDL_Log("R: %d", level.draw_data[0].r);
    SDL_Log("G: %d", level.draw_data[0].g);
    SDL_Log("B: %d", level.draw_data[0].b);
    SDL_Log("Tex ID: %d", level.draw_data[0].tex_id);

    return level;
}