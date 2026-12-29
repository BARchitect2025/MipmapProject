#ifndef ANIMATION_H
#define ANIMATION_H

#include <vector>
#include <unordered_map>
#include <string>

#include "glad/gl.h"
#include "glm/ext/vector_float2.hpp"

#include "renderer.h"

struct Animator {
    struct Animation {
        struct Frame {
            GLfloat u, v, tex_w, tex_h;
        };

        GLfloat framerate;
        std::vector<Frame> frames;
    };

    GLuint tex_ID;
    GLuint current_frame;
    Animation *current_anim;
    std::string current_anim_name;

    double last_frame;

    std::unordered_map<std::string, Animation> animations;

    Animator(const std::string &animation_file, GLuint tex_ID);

    void start_anim(std::string animation, double now);
    void update(double now);

    void draw(
        glm::vec2 pos,
        glm::vec2 extent,
        bool inverted,
        GLuint shader_ID,
        std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
        std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
        const Camera &cam = {glm::vec2(0.0f, 0.0f)}
    ) const;
};

#endif