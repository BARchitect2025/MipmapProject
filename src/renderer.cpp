#include "renderer.h"
#include "camera.h"

extern float aspect_ratio;

void drawQuad(
    GLuint tex_ID,
    GLuint shader_ID,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    GLubyte r, GLubyte g, GLubyte b,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) {
    x -= cam.pos.x;
    y -= cam.pos.y;
    
    if (x > aspect_ratio || x + w < -aspect_ratio || y > 1.0f || y + h < -1.0f) {
        return;
    }

    GLuint64 id = shader_ID;
    id = id << 32;
    id += tex_ID;

    GLuint base_vertex = static_cast<GLuint>(vertex_batches[id].size());

    vertex_batches[id].push_back({x, y, u, v, r, g, b});
    vertex_batches[id].push_back({x + w, y, u + tex_width, v, r, g, b});
    vertex_batches[id].push_back({x + w, y + h, u + tex_width, v + tex_height, r, g, b});
    vertex_batches[id].push_back({x, y + h, u, v + tex_height, r, g, b});

    indices[id].push_back(base_vertex);
    indices[id].push_back(1 + base_vertex);
    indices[id].push_back(3 + base_vertex);
    indices[id].push_back(1 + base_vertex);
    indices[id].push_back(2 + base_vertex);
    indices[id].push_back(3 + base_vertex);
}

void drawQuad(
    GLuint tex_ID,
    GLuint shader_ID,
    glm::vec2 pos,
    glm::vec2 extent,
    glm::vec2 tex_coords,
    glm::vec2 tex_extent,
    GLubyte r, GLubyte g, GLubyte b,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) {
    pos -= cam.pos;

    if (pos.x > aspect_ratio || pos.x + extent.x < -aspect_ratio || pos.y > 1.0f || pos.y + extent.y < -1.0f) {
        return;
    }

    GLuint64 id = shader_ID;
    id <<= 32;
    id += tex_ID;

    GLuint base_vertex = static_cast<GLuint>(vertex_batches[id].size());

    vertex_batches[id].push_back({pos.x, pos.y, tex_coords.x, tex_coords.y, r, g, b});
    vertex_batches[id].push_back({pos.x + extent.x, pos.y, tex_coords.x + tex_extent.x, tex_coords.y, r, g, b});
    vertex_batches[id].push_back({pos.x + extent.x, pos.y + extent.y, tex_coords.x + tex_extent.x, tex_coords.y + tex_extent.y, r, g, b});
    vertex_batches[id].push_back({pos.x, pos.y + extent.y, tex_coords.x, tex_coords.y + tex_extent.y, r, g, b});

    indices[id].push_back(base_vertex);
    indices[id].push_back(1 + base_vertex);
    indices[id].push_back(3 + base_vertex);
    indices[id].push_back(1 + base_vertex);
    indices[id].push_back(2 + base_vertex);
    indices[id].push_back(3 + base_vertex);
}

void drawQuad(
    Rect r,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) {
    r.x -= cam.pos.x;
    r.y -= cam.pos.y;

    if (r.x > aspect_ratio || r.x + r.w < -aspect_ratio || r.y > 1.0f || r.y + r.h < -1.0f) {
        return;
    }

    GLuint64 id = r.shader_ID;
    id <<= 32;
    id += r.tex_ID;

    GLuint base_vertex = static_cast<GLuint>(vertex_batches[id].size());

    vertex_batches[id].push_back({r.x, r.y, r.u, r.v, r.r, r.g, r.b});
    vertex_batches[id].push_back({r.x + r.w, r.y, r.u + r.tex_w, r.v, r.r, r.g, r.b});
    vertex_batches[id].push_back({r.x + r.w, r.y + r.h, r.u + r.tex_w, r.v + r.tex_h, r.r, r.g, r.b});
    vertex_batches[id].push_back({r.x, r.y + r.h, r.u, r.v + r.tex_h, r.r, r.g, r.b});

    indices[id].push_back(base_vertex);
    indices[id].push_back(1 + base_vertex);
    indices[id].push_back(3 + base_vertex);
    indices[id].push_back(1 + base_vertex);
    indices[id].push_back(2 + base_vertex);
    indices[id].push_back(3 + base_vertex);
}
