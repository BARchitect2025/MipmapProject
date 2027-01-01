#ifndef RESOURCE_H
#define RESOURCE_H

#include <filesystem>
#include <string_view>

std::filesystem::path get_resource_path(std::string_view rel_path);

#endif