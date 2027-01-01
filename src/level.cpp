#include <unordered_map>
#include <vector>

#include "audio.h"
#include "glaze/json.hpp"
#include "SDL3/SDL_log.h"

#include "pickups.h"
#include "renderer.h"
#include "resource.h"
#include "tilemap.h"
#include "level.h"
#include "engine.h"

namespace {
    struct RawPickup {
        GLfloat x, y, w, h;
        GLuint tex_ID, shader_ID;
        std::string type;
        std::string chest_item;
        std::string blueprint_type;
        int amount;
        std::string pickup_sound;
    };

    struct TileMapData {
        struct RawTile {
            GLuint tile_ID;
            GLfloat x, y;
        };
        
        struct TileDescriptor {
            GLfloat u, v, tex_w, tex_h; 
            GLfloat tile_width, tile_height;
        };

        GLuint tex_ID, shader_ID;
        
        std::vector<TileDescriptor> tile_descriptors;
        std::vector<RawTile> tiles;
    };

    struct LevelData {
        std::vector<std::string> required_textures;
        std::unordered_map<std::string, std::string> required_sounds;

        GLubyte pickup_map_layer, tilemap_layer;

        std::vector<Box> colliders;
        std::vector<RawPickup> pickups;
        TileMapData tilemap;
    };
};

Level loadLevel(const std::string &file_name, Engine &engine, AudioPlayer &audio_player) {
    LevelData level_data {};
    std::string buffer;

    int num_textures_loaded = engine.getNumLoadedTextures();

    constexpr glz::opts options{
        .comments = true
    };

    auto ec = glz::read_file_json<options>(level_data, get_resource_path(file_name).string().c_str(), buffer);
    if (ec) {
        SDL_Log("Failed to load level: %s", glz::format_error(ec, buffer).c_str());
        return {{}, {}};
    }

    for (const std::string &tex_file_name: level_data.required_textures) {
        engine.loadTexture(tex_file_name);
    }

    for (const auto &[name, path]: level_data.required_sounds) {
        audio_player.loadSound(path, name);
    }

    Level level;
    
    for (const Box &b: level_data.colliders) {
        level.collision_map.addCollider(b);
    }

    level.tilemap.tex_ID = level_data.tilemap.tex_ID + num_textures_loaded;
    level.tilemap.shader_ID = level_data.tilemap.shader_ID;
    level.tilemap.layer = level_data.tilemap_layer;
    
    for (const TileMapData::RawTile raw_tile: level_data.tilemap.tiles) {
        if (raw_tile.tile_ID < level_data.tilemap.tile_descriptors.size()) {
            TileMap::Tile tile;
            tile.x = raw_tile.x;
            tile.y = raw_tile.y;
            tile.w = level_data.tilemap.tile_descriptors[raw_tile.tile_ID].tile_width;
            tile.h = level_data.tilemap.tile_descriptors[raw_tile.tile_ID].tile_height;

            tile.tileset_u = level_data.tilemap.tile_descriptors[raw_tile.tile_ID].u;
            tile.tileset_v = level_data.tilemap.tile_descriptors[raw_tile.tile_ID].v;
            tile.tileset_tex_w = level_data.tilemap.tile_descriptors[raw_tile.tile_ID].tex_w;
            tile.tileset_tex_h = level_data.tilemap.tile_descriptors[raw_tile.tile_ID].tex_h;

            level.tilemap.addTile(tile);
        }
    }

    for (const RawPickup &raw_pickup: level_data.pickups) {
        PickupMap::Pickup p;

        p.draw_rect.layer = level_data.pickup_map_layer;

        p.draw_rect.x = raw_pickup.x;
        p.draw_rect.y = raw_pickup.y;
        p.draw_rect.w = raw_pickup.w;
        p.draw_rect.h = raw_pickup.h;

        p.draw_rect.u = 0.0f;
        p.draw_rect.v = 0.0f;
        p.draw_rect.tex_w = 1.0f;
        p.draw_rect.tex_h = 1.0f;

        p.draw_rect.r = 255;
        p.draw_rect.g = 255;
        p.draw_rect.b = 255;

        p.draw_rect.tex_ID = raw_pickup.tex_ID + num_textures_loaded;
        p.draw_rect.shader_ID = raw_pickup.shader_ID;

        p.pickup_sound = raw_pickup.pickup_sound;

        if (raw_pickup.type == "COIN") {
            // Coins! IDK what they will be used for though. Maybe healing or
            // leveling up stats in safe zones i guess
            p.type = PickupType::COIN;
            p.amount = raw_pickup.amount;
        } else if (raw_pickup.type == "CHEST") {
            p.type = PickupType::CHEST;

            if (raw_pickup.chest_item == "COIN") {
                p.chest_item = ChestItem::COIN;
                p.amount = raw_pickup.amount;
            } else if (raw_pickup.chest_item == "HEAL") {
                // Healing (duh)
                p.chest_item = ChestItem::HEAL;
                p.amount = raw_pickup.amount;
            } else if (raw_pickup.chest_item == "BLUEPRINT") {
                // I will implement blueprints later, just setting up the base game right now
                p.chest_item = ChestItem::BLUEPRINT;
                p.amount = raw_pickup.amount;
            }
        }

        p.collider.x = raw_pickup.x;
        p.collider.y = raw_pickup.y;
        p.collider.w = raw_pickup.w;
        p.collider.h = raw_pickup.h;

        level.pickup_map.pickups.push_back(p);
    }

    return level;
}