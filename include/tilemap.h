#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>
#include <unordered_map>
#include <string>

#include "glad/gl.h"

#include "camera.h"
#include "renderer.h"

struct TileMap {
    struct Tile {
        GLfloat tileset_u, tileset_v;
        GLfloat tileset_tex_w, tileset_tex_h;
        GLfloat x, y;
        GLfloat w, h;
    };

    GLubyte layer;

    GLuint tex_ID, shader_ID;
    std::vector<Tile> tiles;

    void addTile(const Tile &t);

    void draw(
        float pixel_size,
        Renderer &renderer,
        const Camera &cam
    ) const;
};

#endif