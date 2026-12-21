#include <unordered_map>
#include <vector>

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

#include "glad/gl.h"

#include "shader.h"
#include "texture.h"
#include "collisions.h"

struct Vertex {
    GLfloat x, y, u, v;
};

struct Player {
    Box collider;

    float vx, vy;
};

void drawQuad(
    GLuint tex_id,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    float aspect_ratio,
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

    // Use shader and set texture uniform (it will be the same forever)
    basic_shader.use();
    basic_shader.setInt(texture_loc, 0);

    // Vertices per texture, and their indices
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

    // Player variable and movement states
    Player player = {
        .collider{
            0.0f,
            0.5f,
            0.2f,
            0.2f
        },
        .vx = 0.0f,
        .vy = 0.0f
    };
    float vel_y = 0.0f;
    bool jump_pressed = false;
    bool moving_down = false;
    bool moving_right = false;
    bool moving_left = false;

    CollisionMap collision_map;
    collision_map.addCollider({0.0f, 0.0f, 0.6f, 0.2f});

    bool running = true;

    double last_frame = ((double)SDL_GetTicks()) / 1000.0;
    double second_ago = last_frame;

    SDL_Event event;
    while (running) {
        const double now = ((double)SDL_GetTicks()) / 1000.0;
        double delta = now - last_frame;
        last_frame = now;

        if (now - second_ago > 5.0) {
            SDL_Log("Player x: %f", player.collider.x);
            SDL_Log("Player y: %f", player.collider.y);
            SDL_Log("Player vx: %f", player.vx);
            SDL_Log("Player vy: %f", player.vy);
            second_ago = now;
        }

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                width = event.window.data1;
                height = event.window.data2;
                aspect_ratio = (float)width / (float)height;
                glViewport(0, 0, width, height);
            } else if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) {
                    case SDLK_SPACE:
                        jump_pressed = true;
                        break;
                    case SDLK_A:
                        moving_left = true;
                        break;
                    case SDLK_S:
                        moving_down = true;
                        break;
                    case SDLK_D:
                        moving_right = true;
                        break;
                    case SDLK_ESCAPE:
                        running = false;
                }
            } else if (event.type == SDL_EVENT_KEY_UP) {
                switch (event.key.key) {
                    case SDLK_SPACE:
                        jump_pressed = false;
                        break;
                    case SDLK_A:
                        moving_left = false;
                        break;
                    case SDLK_S:
                        moving_down = false;
                        break;
                    case SDLK_D:
                        moving_right = false;
                        break;
                }
            }
        }

        if (moving_right) {
            player.vx = 1.0f;
        }
        
        if (moving_left) {
            player.vx = -1.0f;
        }

        if (!moving_left && !moving_right) {
            player.vx = 0.0f;
        }

        Uint8 collision_flags = COLLIDE_NONE;
        player.collider.x += player.vx * delta;

        collision_flags |= collision_map.collideX(player.collider, player.vx);

        if (collision_flags & (COLLIDE_LEFT | COLLIDE_RIGHT)) {
            player.vx = 0.0f;
        }

        player.collider.y += player.vy * delta;
        collision_flags |= collision_map.collideY(player.collider, player.vy);

        // Jump velocity was calculated by jump vel = gravity * time to peak of jump
        // Gravity being (2 * jump height) / time to peak ** 2
        // Jump height is 2.5 * the player height, or 0.5
        // The time to hte peak of the jump should be 0.35 seconds,
        // And we come out with gravity = about 8.16
        // So jump velocity should be about 2.85

        if (collision_flags & COLLIDE_BOTTOM) {
            // A little downward velocity so collision registers it is colliding
            player.vy = -0.05f;

            if (jump_pressed) {
                player.vy = 2.85f;
            }
        } else {
            player.vy -= 8.16f * delta;
        }
        
        if ((collision_flags & COLLIDE_TOP) && player.vy > 0.0f) {
            player.vy = 0.0f;
        }

        // Reset batch draw buffers
        for (int i = 0; i < textures.size(); i++) {
            vertexBatches[i].clear();
            indices[i].clear();
        }
        drawn_this_frame = 0;

        drawQuad(0, 0.0f, 0.0f, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, aspect_ratio, vertexBatches, indices);

        drawQuad(0, 0.0f - player.collider.x, 0.0f - player.collider.y, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, aspect_ratio, vertexBatches, indices);
        drawQuad(0, 0.4f - player.collider.x, 0.0f - player.collider.y, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, aspect_ratio, vertexBatches, indices);
        drawQuad(1, 0.2f - player.collider.x, 0.0f - player.collider.y, 0.2f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, aspect_ratio, vertexBatches, indices);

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
    for (int i = 0; i < textures.size(); i++) {
        textures[i].destroy();
    }

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

void drawQuad(
    GLuint tex_id,
    float x, float y,
    float w, float h,
    float u, float v,
    float tex_width,
    float tex_height,
    float aspect_ratio,
    std::unordered_map<GLuint, std::vector<Vertex>> &vertexBatches,
    std::unordered_map<GLuint, std::vector<GLuint>> &indices
) {
    if (x > aspect_ratio || x + w < -aspect_ratio || y > 1.0f || y + h < -1.0f) {
        return;
    }

    GLuint base_vertex = static_cast<GLuint>(vertexBatches[tex_id].size());

    vertexBatches[tex_id].push_back({x, y, u, v});
    vertexBatches[tex_id].push_back({x + w, y, u + tex_width, v});
    vertexBatches[tex_id].push_back({x + w, y + h, u + tex_width, v + tex_height});
    vertexBatches[tex_id].push_back({x, y + h, u, v + tex_height});

    indices[tex_id].push_back(base_vertex);
    indices[tex_id].push_back(1 + base_vertex);
    indices[tex_id].push_back(3 + base_vertex);
    indices[tex_id].push_back(1 + base_vertex);
    indices[tex_id].push_back(2 + base_vertex);
    indices[tex_id].push_back(3 + base_vertex);
}
