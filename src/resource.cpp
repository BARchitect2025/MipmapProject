#include <filesystem>

#include "SDL3/SDL_filesystem.h"

#include "resource.h"

std::filesystem::path get_resource_path(std::string_view rel_path) {
    const char* base_path = SDL_GetBasePath();
    if (!base_path) {
        return std::filesystem::path("resources") / rel_path;
    }
    return std::filesystem::path(base_path) / "resources" / rel_path;
}