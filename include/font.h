#ifndef FONT_H
#define FONT_H

#include <vector>
#include <string>

#include "glad/gl.h"

#include "glm/ext/vector_float2.hpp"

#include "renderer.h"

// Flags for drawing text
enum TextDrawFlags : Uint32 {
    NONE = 0,
    POS_CENTER = 1,
};

class Font {
public:
    GLuint tex_ID;

    bool fail_flag;

    void loadFont(const std::string &font_name, GLuint tex_ID);

    Font() = default;
    Font(const Font&) = delete;
    Font& operator=(const Font&) = delete;

    Font(Font&&) noexcept = default;
    Font& operator=(Font&&) noexcept = default;

    void drawText(
        GLubyte layer,
        GLuint shader_ID,
        const std::string &text,
        const glm::vec2 &pos,
        TextDrawFlags flags,
        GLubyte r,
        GLubyte g,
        GLubyte b,
        GLfloat size,
        Renderer &renderer,
        const Camera &cam = {glm::vec2(0.0f, 0.0f)}
    ) const;

    struct Character {
        GLfloat u = 0.0f, v = 0.0f, tex_w = 0.0f, tex_h = 0.0f;
        GLfloat width = 0.0f, height = 0.0f;
        GLfloat xoffset = 0.0f, yoffset = 0.0f, xadvance = 0.0f;
    };
private:
    Character chars[256]{};

    GLuint lineHeight;
    GLuint base;
    GLfloat base_offset;
};

#endif