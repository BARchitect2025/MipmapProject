#include <cmath>

#include "tilemap.h"
#include "renderer.h"

void TileMap::addTile(const Tile &t) {
    tiles.push_back(t);
}

void TileMap::draw(
    float pixel_size,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) const {
    Camera snapped_cam = cam;
    snapped_cam.pos.x = std::round(cam.pos.x / pixel_size) * pixel_size;
    snapped_cam.pos.y = std::round(cam.pos.y / pixel_size) * pixel_size;

    for (int i = 0; i < tiles.size(); i++) {
        const Tile *t = &tiles[i];

        Rect r;

        float x0 = std::round(t->x / pixel_size) * pixel_size;
        float x1 = std::round((t->x + t->w) / pixel_size) * pixel_size;
        float y0 = std::round(t->y / pixel_size) * pixel_size;
        float y1 = std::round((t->y + t->h) / pixel_size) * pixel_size;

        r.x = x0;
        r.y = y0;
        r.w = x1 - x0;
        r.h = y1 - y0;

        r.u = t->tileset_u;
        r.v = t->tileset_v;
        r.tex_w = t->tileset_tex_w;
        r.tex_h = t->tileset_tex_h;

        r.tex_ID = tex_ID;
        r.shader_ID = shader_ID;

        r.r = 255;
        r.g = 255;
        r.b = 255;

        drawQuad(r, vertex_batches, indices, snapped_cam);
    }
}