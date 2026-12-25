#include "SDL3/SDL_log.h"

#include "glaze/glaze.hpp"

#include "font.h"
#include "renderer.h"

// Loads font from a BMFont font descriptor json and png
Font::Font(const std::string &font_name, GLuint tex_ID) {
    this->tex_ID = tex_ID;

    FontData font_data;

    std::string buffer;

    // Make it so glaze does not error when it sees stuff
    // in the json file that I do not have in my struct
    constexpr glz::opts options{.error_on_unknown_keys = false};
    auto ec = glz::read_file_json<options>(font_data, font_name, buffer);
    if (ec) {
        SDL_Log("Could not read font file: %s", glz::format_error(ec, buffer).c_str());
        fail_flag = true;
        return;
    }

    if (font_data.common.scaleW == 0 || font_data.common.scaleH == 0) {
        SDL_Log("Invalid font atlas dimensions in %s.json", font_name.c_str());
        fail_flag = true;
        return;
    }

    float scaleW = (float)font_data.common.scaleW;
    float scaleH = (float)font_data.common.scaleH;

    float norm = (font_data.common.lineHeight > 0) ? (float)font_data.common.lineHeight: scaleH;

    base_offset = (float)font_data.common.base / norm;

    for (int i = 0; i < font_data.chars.size(); i++) {
        FontData::CharacterData c_data = font_data.chars[i];

        // Only do ASCII characters
        if (c_data.id > 255) continue;

        // Tex uvs
        chars[c_data.id].u = (float)c_data.x / scaleW;
        chars[c_data.id].v = 1.0f - ((float)(c_data.y + c_data.height)) / scaleH;
        chars[c_data.id].tex_w = (float)c_data.width / scaleW;
        chars[c_data.id].tex_h = (float)c_data.height / scaleH;

        // Screen space stuff for drawing purposes
        chars[c_data.id].width = (float)c_data.width / norm;
        chars[c_data.id].height = (float)c_data.height / norm;
        chars[c_data.id].xoffset = (float)c_data.xoffset / norm;
        chars[c_data.id].yoffset = (float)c_data.yoffset / norm;
        chars[c_data.id].xadvance = (float)c_data.xadvance / norm;
    }

    fail_flag = false;
}

void Font::drawText(
    GLuint shader_ID,
    const std::string &text,
    const glm::vec2 &pos,
    TextDrawFlags flags,
    GLubyte r,
    GLubyte g,
    GLubyte b,
    GLfloat size,
    std::unordered_map<GLuint64, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint64, std::vector<GLuint>> &indices,
    const Camera &cam
) const {
    int t_len = text.length();

    std::vector<Rect> char_rects;

    glm::vec2 p = pos;

    if (flags & TextDrawFlags::POS_CENTER) {
        float total_width = 0.0f;
        for (unsigned char ch: text) {
            total_width += chars[ch].xadvance * size;
        }
        p.x -= total_width * 0.5f;
        p.y += (base_offset * 0.65f) * size;
    }

    for (unsigned char ch: text) {
        const Character &glyph = chars[ch];

        if (glyph.width > 0.0f && glyph.height > 0.0f) {
            Rect rect {};

            rect.x = p.x + glyph.xoffset * size;
            rect.y = p.y - (glyph.yoffset + glyph.height) * size;
            rect.w = glyph.width * size;
            rect.h = glyph.height * size;

            rect.u = glyph.u;
            rect.v = glyph.v;
            rect.tex_w = glyph.tex_w;
            rect.tex_h = glyph.tex_h;

            rect.r = r;
            rect.g = g;
            rect.b = b;

            rect.tex_ID = tex_ID;
            rect.shader_ID = shader_ID;

            drawQuad(rect, vertex_batches, indices, cam);
        }

        p.x += glyph.xadvance * size;
    }
}
