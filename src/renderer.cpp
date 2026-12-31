#include "renderer.h"
#include "camera.h"
#include "font.h"

extern float aspect_ratio;

// Renderer initialization function
void Renderer::init() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // Make buffers with a default size of 256 quads
    buffer_size = 256;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 4 * buffer_size * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * buffer_size * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);

    // Vertex data pointer stuff so the shader knows where to look
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));
    glEnableVertexAttribArray(0);

    // Texture UV pointer
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));
    glEnableVertexAttribArray(1);

    // Color pointer
    glVertexAttribPointer(2, 3, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex), (void*)offsetof(Vertex, r));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    glBindVertexArray(0);
}

void Renderer::cleanup() {
    shaders.clear();
    textures.clear();
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
    if (EBO) glDeleteBuffers(1, &EBO);

    VAO = 0;
    VBO = 0;
    EBO = 0;
}

void Renderer::loadShader(const std::string &vs_name, const std::string &fs_name) {
    shaders.emplace_back(vs_name, fs_name);
    std::unordered_map<std::string, GLint> s_uniforms = shaders.back().getUniformLocations({"u_Texture", "u_AspectRatio"});

    uniforms.emplace_back(std::make_pair(s_uniforms["u_Texture"], s_uniforms["u_AspectRatio"]));
}

void Renderer::loadTexture(const std::string &tex_path) {
    textures.emplace_back(tex_path);
}

void Renderer::loadTexture(const GLubyte* data, GLuint width, GLuint height) {
    textures.emplace_back(data, width, height);
}

int Renderer::getNumTextures() {
    return textures.size();
}

void Renderer::drawQuad(
    GLuint tex_ID,
    GLuint shader_ID,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    GLubyte r, GLubyte g, GLubyte b,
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

void Renderer::drawQuad(
    GLuint tex_ID,
    GLuint shader_ID,
    glm::vec2 pos,
    glm::vec2 extent,
    glm::vec2 tex_coords,
    glm::vec2 tex_extent,
    GLubyte r, GLubyte g, GLubyte b,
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

void Renderer::drawQuad(
    Rect r,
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

void Renderer::clearBatches() {
    for (auto &[key, buffer]: vertex_batches) {
        buffer.clear();
    }
    
    for (auto &[key, buffer]: indices) {
        buffer.clear();
    }
}

void Renderer::drawBatches() {
    glClearColor(0.2f,0.3f,0.3f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glBindVertexArray(VAO);
    
    for (GLuint i = 0; i < shaders.size(); i++) {
        shaders[i].use();
        shaders[i].setFloat(uniforms[i].second, aspect_ratio);

        for (GLuint j = 0; j < textures.size(); j++) {
            GLuint64 index = i;
            index <<= 32;
            index += j;
            
            if (!indices[index].empty()) {
                textures[j].bind(0);
                
                // Upload vertex data
                glBindBuffer(GL_ARRAY_BUFFER, VBO);

                // Resize the buffer if any of the batches have more than 256 quads to draw
                bool resize_buffer = (vertex_batches[index].size() + 3) > buffer_size * 4;

                if (resize_buffer) {
                    buffer_size = (GLsizei)((vertex_batches[index].size() + 3) / 4);
                    glBufferData(GL_ARRAY_BUFFER, 4 * buffer_size * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);
                }
                glBufferSubData(GL_ARRAY_BUFFER, 0, vertex_batches[index].size() * sizeof(Vertex), vertex_batches[index].data());

                // Upload index data
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

                if (resize_buffer) {
                    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * buffer_size * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);
                }
                glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, indices[index].size() * sizeof(GLuint), indices[index].data());

                // Draw the batched data
                glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices[index].size()), GL_UNSIGNED_INT, 0);
            }
        }
    }
}
