#include "glaze/json.hpp"
#include "SDL3/SDL_log.h"

#include "level.h"

namespace {
    struct LevelData {
        std::vector<Box> colliders;
        std::vector<Rect> draw_data;
    };
};

Level loadLevel(const std::string &file_name) {
    LevelData level_data {};
    std::string buffer;

    auto ec = glz::read_file_json(level_data, file_name, buffer);
    if (ec) {
        SDL_Log("Failed to load level: %s", glz::format_error(ec, buffer).c_str());
        return {{}, {}};
    }

    Level level;
    
    for (const Box &b: level_data.colliders) {
        level.collision_map.addCollider(b);
    }

    level.draw_data = level_data.draw_data;

    return level;
}