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
    // in the json that I do not have in my struct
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

    for (int i = 0; i < font_data.chars.size(); i++) {
        if (font_data.chars[i].id > 255) continue;

        chars[font_data.chars[i].id].x = (float)font_data.chars[i].x / (float)font_data.common.scaleW;
        chars[font_data.chars[i].id].y = 1.0f - ((float)(font_data.chars[i].y + font_data.chars[i].height) / (float)font_data.common.scaleH);

        chars[font_data.chars[i].id].width = (float)font_data.chars[i].width / (float)font_data.common.scaleW;
        chars[font_data.chars[i].id].height = (float)font_data.chars[i].height / (float)font_data.common.scaleH;

        chars[font_data.chars[i].id].xoffset = (float)font_data.chars[i].xoffset / (float)font_data.common.scaleW;
        chars[font_data.chars[i].id].yoffset = (float)font_data.chars[i].yoffset / (float)font_data.common.scaleH;

        chars[font_data.chars[i].id].xadvance = (float)font_data.chars[i].xadvance / (float)font_data.common.scaleW;
    }

    fail_flag = false;
}

void Font::drawText(
    const std::string &text,
    const glm::vec2 &pos,
    Uint32 flags,
    GLubyte r,
    GLubyte g,
    GLubyte b,
    GLfloat size,
    std::unordered_map<GLuint, std::vector<Vertex>> &vertex_batches,
    std::unordered_map<GLuint, std::vector<GLuint>> &indices,
    const Camera &cam
) const {
    int t_len = text.length();

    std::vector<Rect> char_rects;

    glm::vec2 p = pos;

    if (!flags) {
        for (int i = 0; i < t_len; i++) {
            Rect rect {};

            rect.x = p.x;
            rect.y = p.y;

            p.x += chars[text[i]].width * size;

            rect.w = chars[text[i]].width * size;
            rect.h = chars[text[i]].height * size;

            rect.u = chars[text[i]].x;
            rect.v = chars[text[i]].y;
            rect.tex_w = chars[text[i]].width;
            rect.tex_h = chars[text[i]].height;

            rect.r = r;
            rect.g = g;
            rect.b = b;

            rect.tex_ID = tex_ID;

            drawQuad(rect, vertex_batches, indices, cam);
        }
    }
}
