#include "renderer.h"
#include "camera.h"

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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));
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
    GLubyte layer,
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

    GLuint64 id = ((GLuint64)layer << 48) | ((GLuint64)shader_ID << 32) | tex_ID;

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
    GLubyte layer,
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

    GLuint64 id = ((GLuint64)layer << 48) | ((GLuint64)shader_ID << 32) | tex_ID;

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

    GLuint64 id = ((GLuint64)r.layer << 48) | ((GLuint64)r.shader_ID << 32) | r.tex_ID;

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
    
    GLuint current_shader = UINT32_MAX;
    GLuint current_tex = UINT32_MAX;

    for (const auto &[id, vertices]: vertex_batches) {
        const auto &batch_indices = indices[id];

        if (batch_indices.empty()) continue;

        GLuint shader_ID = static_cast<GLuint>((id >> 32) & 0xFFFF);
        GLuint tex_ID = static_cast<GLuint>(id & 0xFFFFFFFF);

        // Only switch shader or texture if theyr actually different
        if (shader_ID != current_shader) {
            current_shader = shader_ID;
            shaders[shader_ID].use();
            shaders[shader_ID].setInt(uniforms[shader_ID].first, 0);
            shaders[shader_ID].setFloat(uniforms[shader_ID].second, aspect_ratio);
        }

        if (tex_ID != current_tex) {
            current_tex = tex_ID;
            textures[tex_ID].bind(0);
        }

        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        // Only resize if we must as buffer resizing is slow
        bool resize_buffer = (vertices.size() + 3) > buffer_size * 4;

        if (resize_buffer) {
            buffer_size = static_cast<GLsizei>((vertices.size() + 3) / 4);
            glBufferData(GL_ARRAY_BUFFER, 4 * buffer_size * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);
        }
        
        // Set the actual vertex data for the shader
        glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());

        // Now the index buffer
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        if (resize_buffer) {
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * buffer_size * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);
        }

        // And set it
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, batch_indices.size() * sizeof(GLuint), batch_indices.data());

        // DRAW
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(batch_indices.size()), GL_UNSIGNED_INT, 0);
    }
}
