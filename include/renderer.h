#ifndef RENDERING_H
#define RENDERING_H

#include <map>
#include <vector>

#include "glm/ext/vector_float2.hpp"

#include "glad/gl.h"

#include "camera.h"
#include "shader.h"
#include "texture.h"

struct Vertex {
    GLfloat x, y, u, v;
    GLubyte r, g, b;
};

struct Rect {
    GLfloat x, y, w, h, u, v, tex_w, tex_h;
    GLubyte r, g, b, layer;

    GLuint tex_ID, shader_ID;
};

class Renderer {
public:
    double aspect_ratio;

    void init();
    void cleanup();

    void loadShader(const std::string &vs_name, const std::string &fs_name);

    void loadTexture(const std::string &tex_path);
    void loadTexture(const GLubyte* data, GLuint width, GLuint height);
    int getNumTextures();

    void drawQuad(
        GLubyte layer,
        GLuint tex_ID,
        GLuint shader_ID,
        float x, float y,
        float w, float h,
        float u, float v,
        float tex_width,
        float tex_height,
        GLubyte r, GLubyte g, GLubyte b,
        const Camera &cam = {glm::vec2(0.0f, 0.0f)}
    );

    void drawQuad(
        GLubyte layer,
        GLuint tex_ID,
        GLuint shader_ID,
        glm::vec2 pos,
        glm::vec2 extent,
        glm::vec2 tex_coords,
        glm::vec2 tex_extent,
        GLubyte r, GLubyte g, GLubyte b,
        const Camera &cam = {glm::vec2(0.0f, 0.0f)}
    );

    void drawQuad(
        Rect r,
        const Camera &cam = {glm::vec2(0.0f, 0.0f)}
    );

    void clearBatches();
    void drawBatches();
private:
    GLsizei buffer_size;
    GLuint VBO, VAO, EBO;

    std::vector<Shader> shaders;
    std::vector<std::pair<GLint, GLint>> uniforms;
    
    std::vector<Texture> textures;

    std::map<GLuint64, std::vector<Vertex>> vertex_batches;
    std::map<GLuint64, std::vector<GLuint>> indices;
};

#endif
