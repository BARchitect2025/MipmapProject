#include "SDL3/SDL_log.h"

#include "glaze/json.hpp"

#include "animation.h"
#include "renderer.h"

namespace {
    struct RawFrame {
        float x, y, w, h;
    };

    struct RawAnimation {
        GLuint framerate;
        std::string name;
        std::vector<RawFrame> frames;
    };

    struct AnimationData {
        float sheet_width, sheet_height;
        std::vector<RawAnimation> animations;
    };
};

Animator::Animator(const std::string &animation_file, GLuint tex_ID) {
    current_frame = 0;
    current_anim = nullptr;
    current_anim_name = "";

    this->tex_ID = tex_ID;

    AnimationData data {};

    std::string buffer;
    auto ec = glz::read_file_json(data, animation_file, buffer);
    if (ec) {
        SDL_Log("Failed to load animation JSON: %s", glz::format_error(ec, buffer).c_str());
        return;
    }

    animations.reserve(data.animations.size());
    for (const auto& raw_anim: data.animations) {
        Animation anim;
        anim.framerate = 1.0 / raw_anim.framerate;
        anim.frames.reserve(raw_anim.frames.size());

        for (const auto &frame: raw_anim.frames) {
            anim.frames.push_back(Animation::Frame{
                .u = frame.x / data.sheet_width,
                .v = frame.y / data.sheet_height,
                .tex_w = frame.w / data.sheet_width,
                .tex_h = frame.h / data.sheet_height
            });
        }
        animations[raw_anim.name] = anim;
    }
}

void Animator::start_anim(std::string animation, double now) {
    if (!animations.contains(animation)) {
        return;
    }

    last_frame = now;
    current_anim = &animations[animation];
    current_anim_name = animation;
    current_frame = 0;
}

void Animator::update(double now) {
    if (current_anim_name != "" && current_anim != nullptr && !current_anim->frames.empty()) {
        while (now - last_frame >= current_anim->framerate) {
            last_frame += current_anim->framerate;
            current_frame = (current_frame + 1) % current_anim->frames.size();
        }
    }
}

void Animator::draw(
    glm::vec2 pos,
    glm::vec2 extent,
    bool inverted,
    GLuint shader_ID,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) const {
    if (current_anim == nullptr) return;
    
    Rect rect;

    rect.x = pos.x;
    rect.y = pos.y;
    rect.w = extent.x;
    rect.h = extent.y;

    if (!inverted) {
        rect.u = current_anim->frames[current_frame].u;
        rect.v = current_anim->frames[current_frame].v;
        rect.tex_w = current_anim->frames[current_frame].tex_w;
        rect.tex_h = current_anim->frames[current_frame].tex_h;
    } else {
        GLfloat u, tex_w;
        u = current_anim->frames[current_frame].u;
        tex_w = current_anim->frames[current_frame].tex_w;

        u += tex_w;
        tex_w = -tex_w;

        rect.u = u;
        rect.v = current_anim->frames[current_frame].v;
        rect.tex_w = tex_w;
        rect.tex_h = current_anim->frames[current_frame].tex_h;
    }

    rect.shader_ID = shader_ID;
    rect.tex_ID = tex_ID;

    rect.r = 255;
    rect.g = 255;
    rect.b = 255;

    drawQuad(rect, vertex_batches, indices, cam);
}