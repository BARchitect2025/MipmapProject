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

std::vector<GLfloat> vertices;
std::vector<GLuint> indices;
int drawn_this_frame = 0;

void draw_quad(float x, float y, float w, float h, float u, float v, float tex_width, float tex_height);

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

    Texture exampleTex("resources/textures/example.bmp");
    if (exampleTex.ID == 0) {
        SDL_Log("Texture failed to load! Working dir: %s", SDL_GetCurrentDirectory());
    }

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

    // Vertex array, vertex buffer, element buffer
    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // Prepare vertex buffer with room for 4096 floats, which equates to 256 quads
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 16 * 256 * sizeof(GLfloat), nullptr, GL_DYNAMIC_DRAW);

    // Prepare index buffer with room for 1536 ints, which is also 256 quads
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * 256 * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);

    // Set the pointer for layout(location = 0) so the vertex shader can take in the vec2 vertex data
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Set the pointer for location 1 for texture coordinates (uv)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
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

        vertices.clear();
        indices.clear();

        draw_quad(0.0f, 0.0f, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f);
        draw_quad(0.2f, 0.2f, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f);

        glClearColor(0.2f,0.3f,0.3f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        basic_shader.use();
        basic_shader.setFloat(aspect_loc, aspect_ratio);

        exampleTex.bind(0);

        glBindVertexArray(VAO);

        if (!indices.empty()) {
            // Bind vertex buffer and upload vertex data to gpu
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(float), vertices.data());

            // Upload index data to gpu
            glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, indices.size() * sizeof(GLuint), indices.data());

            // Draw the quads
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
        }

        drawn_this_frame = 0;

        SDL_GL_SwapWindow(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    basic_shader.destroy();
    exampleTex.destroy();

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

void draw_quad(float x, float y, float w, float h, float u, float v, float tex_width, float tex_height) {
    vertices.push_back(x);
    vertices.push_back(y);
    vertices.push_back(u);
    vertices.push_back(v);

    vertices.push_back(x + w);
    vertices.push_back(y);
    vertices.push_back(u + tex_width);
    vertices.push_back(v);

    vertices.push_back(x + w);
    vertices.push_back(y + h);
    vertices.push_back(u + tex_width);
    vertices.push_back(v + tex_height);

    vertices.push_back(x);
    vertices.push_back(y + h);
    vertices.push_back(u);
    vertices.push_back(v + tex_height);

    indices.push_back(drawn_this_frame * 4);
    indices.push_back(1 + drawn_this_frame * 4);
    indices.push_back(3 + drawn_this_frame * 4);
    indices.push_back(1 + drawn_this_frame * 4);
    indices.push_back(2 + drawn_this_frame * 4);
    indices.push_back(3 + drawn_this_frame * 4);

    drawn_this_frame++;
}
