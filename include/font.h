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

    Font(const std::string &font_name, GLuint tex_ID);

    Font(const Font&) = delete;
    Font& operator=(const Font&) = delete;

    Font(Font&&) noexcept = default;
    Font& operator=(Font&&) noexcept = default;

    void drawText(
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
        const Camera &cam = {glm::vec2(0.0f, 0.0f)}
    ) const;

    struct FontData {
        struct CharacterData {
            GLuint id = 0;
            GLuint x = 0, y = 0, width = 0, height = 0;
            GLint xoffset = 0, yoffset = 0, xadvance = 0;
        };

        struct Common {
            GLuint lineHeight = 0;
            GLuint base = 0;
            GLuint scaleW = 0;
            GLuint scaleH = 0;
        };

        Common common;
        std::vector<std::string> pages;
        std::vector<CharacterData> chars;
    };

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