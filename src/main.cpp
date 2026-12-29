#include <unordered_map>
#include <vector>
#include <cmath>

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"

#include "glad/gl.h"

#include "glm/ext/vector_float2.hpp"

#include "shader.h"
#include "texture.h"
#include "collisions.h"
#include "player.h"
#include "camera.h"
#include "renderer.h"
#include "level.h"
#include "font.h"
#include "animation.h"

float aspect_ratio;

int main(int argc, char* argv[]) {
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

    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

    int width = 800, height = 600;
    aspect_ratio = (float)width / (float)height;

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

    glEnable(GL_MULTISAMPLE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Vertex array, vertex buffer, element buffer
    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // Prepare vertex buffer with room for 1024 vertices, which equates to 256 quads
    GLsizei buffer_size = 256;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 4 * buffer_size * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);

    // Prepare index buffer with room for 1536 ints, which is also 256 quads
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * buffer_size * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);

    // Set the pointer for layout(location = 0) so the vertex shader can take in the vec2 vertex data
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));
    glEnableVertexAttribArray(0);

    // Set the pointer for location 1 for texture coordinates (uv)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));
    glEnableVertexAttribArray(1);

    // Set tje pointer for location 2 for color (this makes it possible to do untextured rectangles)
    glVertexAttribPointer(2, 3, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex), (void*)offsetof(Vertex, r));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    glBindVertexArray(0);

    // Enclosed it in a block to make segfault not happen when textures
    // and shaders try to de-init themselves after opengl context is gone
    {
        Animator player_animator("resources/textures/placeholder1.json", 2);
        std::vector<Texture> textures;

        GLubyte white[] = {255, 255, 255, 255};

        // For untextured quads
        textures.emplace_back(white, 1, 1);

        // Font texture
        textures.emplace_back("resources/fonts/Pixel12x10.png");

        // Placeholders for now, my team is making the real things (i hope)
        textures.emplace_back("resources/textures/placeholder1.png");
        textures.emplace_back("resources/textures/tilemap.png");
        textures.emplace_back("resources/textures/coin.png");

        Font pixel_font("resources/fonts/Pixel12x10.json", 1);

        // Shader vector for all my shaders
        std::vector<Shader> shaders;
        shaders.emplace_back("resources/shaders/basic.vert", "resources/shaders/basic.frag");

        std::unordered_map<std::string, GLint> shader_uniforms = shaders[0].getUniformLocations({"u_Texture", "u_AspectRatio"});
        
        shaders[0].use();
        shaders[0].setInt(shader_uniforms["u_Texture"], 0);

        GLint aspect_locs[1] = {shader_uniforms["u_AspectRatio"]};

        // Load the level
        std::string l1_name = "resources/levels/level1.json";
        Level level = loadLevel(l1_name);

        // Vertices per texture, and their indices
        std::unordered_map<GLuint64, std::vector<Vertex>> vertex_batches;
        std::unordered_map<GLuint64, std::vector<GLuint>> indices;
        int drawn_this_frame = 0;

        // Player variable and movement states
        Player player = {
            .collider{
                -0.25f,
                0.5f,
                0.1f,
                0.1f
            },
            .velocity = glm::vec2(0.0f, 0.0f),
            .coins = 0,
            .health = 50
        };
        bool w_pressed = false;
        bool jump_pressed = false;
        bool jump_held = false;
        double last_jump = 0.0f;

        bool jumped = false;
        bool double_jumped = false;
        bool moving_right = false;
        bool moving_left = false;

        bool left_clicked = false;

        double fell_off_time = 0.0f;
        bool grounded_last_frame = false;

        Camera camera = {
            .pos = glm::vec2(player.collider.x, player.collider.y)
        };

        bool running = true;
        bool main_menu = true;
        bool pause_menu = false;

        glm::vec2 mouse_pos_normalized = glm::vec2(0.0f);

        double last_frame = ((double)SDL_GetTicks()) / 1000.0;
        double five_seconds_ago = last_frame;

        SDL_Event event;
        while (running) {
            const double now = ((double)SDL_GetTicks()) / 1000.0;
            double delta = now - last_frame;
            last_frame = now;

            delta = std::min(delta, 0.05);

            if (now - five_seconds_ago > 5.0) {
                SDL_Log("Player x: %f", player.collider.x);
                SDL_Log("Player y: %f", player.collider.y);
                SDL_Log("Player vx: %f", player.velocity.x);
                SDL_Log("Player vy: %f", player.velocity.y);
                SDL_Log("Screen width: %d", width);
                SDL_Log("Screen height: %d", height);
                five_seconds_ago = now;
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
                        case SDLK_W:
                            w_pressed = true;
                            break;
                        case SDLK_A:
                            moving_left = true;
                            break;
                        case SDLK_D:
                            moving_right = true;
                            break;
                        case SDLK_ESCAPE:
                            pause_menu = (!main_menu && !pause_menu);
                            break;
                    }
                } else if (event.type == SDL_EVENT_KEY_UP) {
                    switch (event.key.key) {
                        case SDLK_SPACE:
                            jump_pressed = false;
                        case SDLK_W:
                            w_pressed = false;
                            jump_held = false;
                            break;
                        case SDLK_A:
                            moving_left = false;
                            break;
                        case SDLK_D:
                            moving_right = false;
                            break;
                    }
                } else if (event.type == SDL_EVENT_MOUSE_MOTION) {
                    mouse_pos_normalized.x = ((event.motion.x / ((double)width / 2.0)) - 1.0) * aspect_ratio;
                    mouse_pos_normalized.y = 1.0 - (event.motion.y / ((double)height / 2.0));
                } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                    left_clicked = (event.button.button == SDL_BUTTON_LEFT);
                } else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                    left_clicked = !(event.button.button == SDL_BUTTON_LEFT);
                }
            }

            // Reset batch draw buffers
            for (auto &[key, batch]: vertex_batches) {
                batch.clear();
            }

            for (auto &[key, index_batch]: indices) {
                index_batch.clear();
            }
            drawn_this_frame = 0;

            float pixel_size = 2.0f / static_cast<float>(height);

            if (!main_menu) {
                if (!pause_menu) {
                    float target_move_dir = 0.0f;
                    if (moving_right) target_move_dir += 1.0f;
                    if (moving_left) target_move_dir -= 1.0f;

                    if (target_move_dir != 0.0f) {
                        if ((target_move_dir > 0.0f && player.velocity.x < 1.0f) || (target_move_dir < 0.0f && player.velocity.x > -1.0f)) {
                            player.velocity.x += target_move_dir;

                            // Clamp movement speed
                            if (target_move_dir > 0.0f && player.velocity.x > 1.0f) {
                                player.velocity.x = 1.0f;
                            } else if (target_move_dir < 0.0f && player.velocity.x < -1.0f) {
                                player.velocity.x = -1.0f;
                            }
                        }
                    }

                    float dir = (player.velocity.x > 0.0f) ? 1.0f: -1.0f;
                    
                    if (SDL_fabsf(player.velocity.x) < 0.05f) {
                        player.velocity.x = 0.0f;
                    } else {
                        player.velocity.x -= 5.0f * delta * dir;
                    }

                    if ((jumped && !double_jumped) && (jump_pressed && !jump_held) && now - last_jump < 0.2 && player.velocity.x != 0.0f) {
                        player.velocity.x += (player.velocity.x > 0.0f) ? 3.0f: -3.0f;
                    }

                    Uint8 collision_flags = COLLIDE_NONE;
                    player.collider.x += player.velocity.x * delta;

                    collision_flags |= level.collision_map.collideX(player.collider, player.velocity);

                    if (collision_flags & (COLLIDE_LEFT | COLLIDE_RIGHT)) {
                        player.velocity.x = 0.0f;
                    }

                    player.collider.y += player.velocity.y * delta;
                    collision_flags |= level.collision_map.collideY(player.collider, player.velocity);

                    // Jump velocity was calculated by jump vel = gravity * time to peak of jump
                    // Gravity being (2 * jump height) / time to peak ** 2
                    // Jump height is 2.5 * the player height, or 0.5
                    // The time to hte peak of the jump should be 0.35 seconds,
                    // And we come out with gravity = about 8.16
                    // So jump velocity should be about 2.85

                    bool collide_bottom = false;

                    if (collision_flags & COLLIDE_BOTTOM) {
                        // A little downward velocity so collision registers it is colliding
                        player.velocity.y = -0.05f;

                        collide_bottom = true;

                        grounded_last_frame = true;

                        jumped = false;
                        double_jumped = false;
                    } else {
                        player.velocity.y -= 8.16f * delta;

                        if (grounded_last_frame && !jumped) {
                            fell_off_time = now;
                        }
                        grounded_last_frame = false;
                    }
                    
                    if ((collision_flags & COLLIDE_TOP) && player.velocity.y > 0.0f) {
                        player.velocity.y = 0.0f;
                    }

                    bool can_jump = !jumped && (collide_bottom || (now - fell_off_time < 0.1f));
                    bool can_double_jump = !can_jump && !double_jumped;

                    if ((jump_pressed && !jump_held) && (can_jump || can_double_jump)) {
                        if (can_jump)  {
                            jumped = true;
                        } else {
                            double_jumped = true;
                        }
                        player.velocity.y = 2.85f;

                        jump_held = true;

                        last_jump = now;
                    }

                    camera.update(player, delta);
                }

                // Player
                if (player.velocity.x == 0.0f && player_animator.current_anim_name != "idle") {
                    player_animator.start_anim("idle", now);
                } else if (player.velocity.x != 0.0f && player_animator.current_anim_name != "walk") {
                    player_animator.start_anim("walk", now);
                }

                player_animator.update(now);

                player_animator.draw(
                    glm::vec2(player.collider.x, player.collider.y),
                    glm::vec2(0.1),
                    player.velocity.x < 0.0f,
                    0,
                    vertex_batches,
                    indices,
                    camera
                );
                
                level.pickup_map.checkPickupCollision(player, w_pressed);

                float pixel_size = 2.0f / static_cast<float>(height);

                level.pickup_map.draw(vertex_batches, indices, camera);
                level.tilemap.draw(pixel_size, vertex_batches, indices, camera);

                pixel_font.drawText(0,
                    "Coins: " + std::to_string(player.coins),
                    glm::vec2(0.0f, 0.9f),
                    POS_CENTER,
                    0,
                    0,
                    0,
                    0.125f,
                    vertex_batches,
                    indices
                );
            } else {
                GLubyte color = (collidePoint({-0.4f, -0.1f, 0.8f, 0.2f}, mouse_pos_normalized)) ? 120: 180;
                if (color == 120 && left_clicked) {
                    main_menu = false;
                }
                drawQuad(0, 0, -0.4f, -0.1f, 0.8f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, color, color, color, vertex_batches, indices);
                pixel_font.drawText(
                    0,
                    "Main Menu",
                    glm::vec2(0.0f, 0.5f),
                    POS_CENTER,
                    ((SDL_cos(now) + 1.0) * 127.5),
                    ((SDL_sin(now) + 1.0) * 127.5),
                    ((SDL_cos(now + (SDL_PI_D / 2.0)) + 1.0) * 127.5),
                    0.125f,
                    vertex_batches,
                    indices
                );
                pixel_font.drawText(
                    0,
                    "Play",
                    glm::vec2(0.0f),
                    POS_CENTER,
                    20,
                    20,
                    20,
                    0.125f,
                    vertex_batches,
                    indices
                );
            }

            glClearColor(0.2f,0.3f,0.3f,1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glBindVertexArray(VAO);

            // Batch a draw call for every different texture
            for (GLuint i = 0; i < shaders.size(); i++) {
                shaders[i].use();
                shaders[i].setFloat(aspect_locs[i], aspect_ratio);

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

            // Swap framebuffer
            SDL_GL_SwapWindow(window);
        }
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
