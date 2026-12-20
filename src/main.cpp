#include <unordered_map>
#include <vector>

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_filesystem.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

#include "glad/gl.h"

#include "shader.h"
#include "texture.h"

struct Vertex {
    GLfloat x, y, u, v;
};

void draw_quad(
    GLuint tex_id,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    std::unordered_map<GLuint, std::vector<Vertex>> &vertices,
    std::unordered_map<GLuint, std::vector<GLuint>> &indices
);

int main() {
    SDL_SetAppMetadata("Mipmap Game", "0.0.0", "com.barchitect.mipmapgame");

    // Init SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL could not initialize: %s", SDL_GetError());
        return -1;
    }

    // Set OpenGL version
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    int width = 800, height = 600;
    float aspect_ratio = (float)width / (float)height;

    // Make the window with prepared OpenGL version stuff
    SDL_Window* window = SDL_CreateWindow("MipmapGame", width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (window == nullptr) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    // OpenGL context creation
    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (!context) {
        SDL_Log("Couldn't create GL context: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    SDL_GL_SetSwapInterval(1);

    // Load OpenGL functions with GLAD
    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
        SDL_Log("Failed to initialize GLAD");
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    std::vector<Texture> textures;
    textures.emplace_back("resources/textures/placeholder1.png");
    textures.emplace_back("resources/textures/placeholder2.png");

    Shader basic_shader("resources/shaders/basic.vert", "resources/shaders/basic.frag");
    std::unordered_map<std::string, GLint> shader_uniforms = basic_shader.getUniformLocations({"u_Texture", "u_AspectRatio"});
    GLint texture_loc = shader_uniforms["u_Texture"];
    GLint aspect_loc = shader_uniforms["u_AspectRatio"];

    basic_shader.use();
    basic_shader.setInt(texture_loc, 0);

    // GLfloat vertices[] = {
    //     // x, y, u, v
    //     // Quad 1
    //     0.2f, 0.2f, 1.0f, 1.0f,
    //     0.2f, 0.0f, 1.0f, 0.0f,
    //     0.0f, 0.0f, 0.0f, 0.0f,
    //     0.0f, 0.2f, 0.0f, 1.0f,
    //     // Quad 2
    //     -0.2f, -0.2f, 1.0f, 1.0f,
    //     -0.2f, 0.0f, 1.0f, 0.0f,
    //     0.0f, 0.0f, 0.0f, 0.0f,
    //     0.0f, -0.2f, 0.0f, 1.0f,
    //     // Quad 3
    //     -0.2f, 0.4f, 1.0f, 1.0f,
    //     -0.2f, 0.2f, 1.0f, 0.0f,
    //     0.0f, 0.2f, 0.0f, 0.0f,
    //     0.0f, 0.4f, 0.0f, 1.0f
    // };
    // GLuint indices[] = {
    //     // Quad 1
    //     0, 1, 3,
    //     1, 2, 3,
    //     // Quad 2
    //     4, 5, 7,
    //     5, 6, 7,
    //     // Quad 3
    //     8, 9, 11,
    //     9, 10, 11
    // };

    std::unordered_map<GLuint, std::vector<Vertex>> vertexBatches;
    std::unordered_map<GLuint, std::vector<GLuint>> indices;
    int drawn_this_frame = 0;

    // Vertex array, vertex buffer, element buffer
    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // Prepare vertex buffer with room for 1024 vertices, which equates to 256 quads
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 4 * 256 * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);

    // Prepare index buffer with room for 1536 ints, which is also 256 quads
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * 256 * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);

    // Set the pointer for layout(location = 0) so the vertex shader can take in the vec2 vertex data
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));
    glEnableVertexAttribArray(0);

    // Set the pointer for location 1 for texture coordinates (uv)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    glBindVertexArray(0);

    bool running = true;

    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                width = event.window.data1;
                height = event.window.data2;
                aspect_ratio = (float)width / (float)height;
                glViewport(0, 0, width, height);
            }
        }

        const double now = ((double)SDL_GetTicks()) / 1000.0;

        // Reset batch draw buffers
        for (int i = 0; i < textures.size(); i++) {
            vertexBatches[i].clear();
            indices[i].clear();
        }
        drawn_this_frame = 0;

        draw_quad(0, 0.0f, 0.0f, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, vertexBatches, indices);
        draw_quad(1, 0.2f, 0.0f, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, vertexBatches, indices);

        glClearColor(0.2f,0.3f,0.3f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        basic_shader.use();
        basic_shader.setFloat(aspect_loc, aspect_ratio);

        glBindVertexArray(VAO);

        // Batch a draw call for every different texture
        for (GLuint i = 0; i < textures.size(); i++) {
            if (!indices[i].empty()) {
                textures[i].bind(0);
                
                // Upload vertex data
                glBindBuffer(GL_ARRAY_BUFFER, VBO);
                glBufferSubData(GL_ARRAY_BUFFER, 0, vertexBatches[i].size() * sizeof(Vertex), vertexBatches[i].data());

                // Upload index data
                glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, indices[i].size() * sizeof(GLuint), indices[i].data());

                // Draw the batched data
                glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices[i].size()), GL_UNSIGNED_INT, 0);
            }
        }

        // Swap framebuffer
        SDL_GL_SwapWindow(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    basic_shader.destroy();
    textures[0].destroy();
    textures[1].destroy();

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

void draw_quad(
    GLuint tex_id,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    std::unordered_map<GLuint, std::vector<Vertex>> &vertexBatches,
    std::unordered_map<GLuint, std::vector<GLuint>> &indices
) {
    GLuint base_vertex = static_cast<GLuint>(vertexBatches[tex_id].size());

    vertexBatches[tex_id].push_back({x, y, u, v});
    vertexBatches[tex_id].push_back({x + w, y, u + tex_width, v});
    vertexBatches[tex_id].push_back({x + w, y + h, u + tex_width, v + tex_height});
    vertexBatches[tex_id].push_back({x, y + h, u, v + tex_height});

    indices[tex_id].push_back(base_vertex * 4);
    indices[tex_id].push_back(1 + base_vertex * 4);
    indices[tex_id].push_back(3 + base_vertex * 4);
    indices[tex_id].push_back(1 + base_vertex * 4);
    indices[tex_id].push_back(2 + base_vertex * 4);
    indices[tex_id].push_back(3 + base_vertex * 4);
}
