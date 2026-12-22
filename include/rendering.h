#ifndef RENDERING_H
#define RENDERING_H

#include <unordered_map>
#include <vector>

#include "glm/ext/vector_float2.hpp"

#include "glad/gl.h"

#include "camera.h"

struct Vertex {
    GLfloat x, y, u, v;
};

void drawQuad(
    GLuint tex_id,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    std::unordered_map<GLuint, std::vector<Vertex>> &vertexBatches,
    std::unordered_map<GLuint, std::vector<GLuint>> &indices,
    const Camera &cam
);

void drawQuad(
    GLuint tex_id,
    glm::vec2 pos,
    glm::vec2 extent,
    glm::vec2 tex_coords,
    glm::vec2 tex_extent,
    std::unordered_map<GLuint, std::vector<Vertex>> &vertexBatches,
    std::unordered_map<GLuint, std::vector<GLuint>> &indices,
    const Camera &cam
);

#endif