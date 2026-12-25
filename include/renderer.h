#ifndef RENDERING_H
#define RENDERING_H

#include <unordered_map>
#include <vector>

#include "glm/ext/vector_float2.hpp"

#include "glad/gl.h"

#include "camera.h"

struct Vertex {
    GLfloat x, y, u, v;
    GLubyte r, g, b;
};

struct Rect {
    GLfloat x, y, w, h, u, v, tex_w, tex_h;
    GLubyte r, g, b;

    GLuint tex_ID, shader_ID;
};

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
    const Camera &cam = {glm::vec2(0.0f, 0.0f)}
);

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
    const Camera &cam = {glm::vec2(0.0f, 0.0f)}
);

void drawQuad(
    Rect r,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam = {glm::vec2(0.0f, 0.0f)}
);

#endif
