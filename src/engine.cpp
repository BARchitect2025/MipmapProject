#include "SDL3/SDL_filesystem.h"
#include "SDL3/SDL_video.h"

#include "engine.h"
#include "level.h"

Engine::~Engine() {
    renderer.cleanup();
    if (context) SDL_GL_DestroyContext(context);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Engine::init() {
    SDL_SetAppMetadata("Peppermint", "0.0.0", "com.barchitect.peppermint");

    // Init SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL could not initialize: %s", SDL_GetError());
        return false;
    }

    // OpenGL version
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    // For MSAA to make it look a little better
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

    // WIndow creation stuff
    window_width = 800;
    window_height = 600;

    aspect_ratio = (float)window_width / (float)window_height;

    window = SDL_CreateWindow("Peppermint", window_width, window_height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (window == nullptr) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    // Create OpenGL context
    context = SDL_GL_CreateContext(window);
    if (!context) {
        SDL_Log("Couldn't create OpenGL context: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    SDL_GL_SetSwapInterval(1);

    // OpenGL function pointer retrieval via GLAD
    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
        SDL_Log("Failed to initialize GLAD");
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    glEnable(GL_MULTISAMPLE);

    // Enable transparent textures
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if (!audio_player.init()) {
        SDL_Log("Audio player could not initialize! Quitting app!");
    }

    renderer.init();

    renderer.aspect_ratio = aspect_ratio;

    renderer.loadShader("shaders/basic.vert", "shaders/basic.frag");
    
    // Load the base textures
    const GLubyte white[] = {255, 255, 255, 255};
    renderer.loadTexture(white, 1, 1);
    loadTexture("fonts/Pixel12x10.png");
    loadTexture("textures/placeholder1.png");

    // And the font, assigning it its corresponding texture index in the vector
    font.loadFont("fonts/Pixel12x10.json", 1);

    loaded_level = loadLevel("map.json", *this, audio_player);

    // Initialize the player
    player.collider.x = 0.0f;
    player.collider.y = 0.5f;
    player.collider.w = 0.1f;
    player.collider.h = 0.1f;

    player.velocity = glm::vec2(0.0f);

    player.coins = 0;
    player.health = 50;

    player_cam.pos = glm::vec2(player.collider.x, player.collider.y);

    player_animator = Animator("textures/placeholder1.json", 2);

    return true;
}

// Run function for the engine with the game loop
void Engine::run() {
    // Default vals for ALL the game flags and stuff
    game_flags.w_pressed = false;

    game_flags.jump_pressed = false;
    game_flags.jump_held = false;
    game_flags.jumped = false;
    game_flags.double_jumped = false;
    game_flags.last_jump = 0.0;

    game_flags.moving_right = false;
    game_flags.moving_left = false;

    game_flags.left_clicked = false;

    game_flags.grounded_last_frame = false;
    game_flags.player_fell_off_time = 0.0;

    game_flags.normalized_mouse_pos = glm::vec2(-2.0f);

    game_flags.main_menu = true;
    game_flags.pause_menu = false;

    game_flags.running = true;

    game_flags.last_frame = ((double)SDL_GetTicks()) / 1000.0;
    game_flags.five_seconds_ago = game_flags.last_frame;

    // SDL event listening so I can set the flags the right way
    SDL_Event event;

    while (game_flags.running) {
        const double now = ((double)SDL_GetTicks()) / 1000.0;
        double delta = now - game_flags.last_frame;
        game_flags.last_frame = now;

        delta = std::min(delta, 0.05);

        if (now - game_flags.five_seconds_ago > 5.0) {
            SDL_Log("Player x: %f", player.collider.x);
            SDL_Log("Player y: %f", player.collider.y);
            SDL_Log("Player vx: %f", player.velocity.x);
            SDL_Log("Player vy: %f", player.velocity.y);
            SDL_Log("Screen width: %d", window_width);
            SDL_Log("Screen height: %d", window_height);
            game_flags.five_seconds_ago = now;
        }

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                game_flags.running = false;
            } else if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                // Window resizing and aspect ratio stuff
                window_width = event.window.data1;
                window_height = event.window.data2;

                aspect_ratio = (float)window_width / (float)window_height;
                renderer.aspect_ratio = aspect_ratio;

                glViewport(0, 0, window_width, window_height);
            } else if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) {
                    case SDLK_SPACE:
                        game_flags.jump_pressed = true;
                        break;
                    case SDLK_W:
                        game_flags.w_pressed = true;
                        break;
                    case SDLK_A:
                        game_flags.moving_left = true;
                        break;
                    case SDLK_D:
                        game_flags.moving_right = true;
                        break;
                    case SDLK_ESCAPE:
                        game_flags.pause_menu = (!game_flags.main_menu && !game_flags.pause_menu);
                        break;
                }
            } else if (event.type == SDL_EVENT_KEY_UP) {
                switch (event.key.key) {
                    case SDLK_SPACE:
                        game_flags.jump_pressed = false;
                        game_flags.jump_held = false;
                        break;
                    case SDLK_W:
                        game_flags.w_pressed = false;
                        break;
                    case SDLK_A:
                        game_flags.moving_left = false;
                        break;
                    case SDLK_D:
                        game_flags.moving_right = false;
                        break;
                }
            } else if (event.type == SDL_EVENT_MOUSE_MOTION) {
                game_flags.normalized_mouse_pos.x = ((event.motion.x / ((double)window_width / 2.0)) - 1.0) * aspect_ratio;
                game_flags.normalized_mouse_pos.y = 1.0 - (event.motion.y / ((double)window_height / 2.0));
            } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                game_flags.left_clicked = (event.button.button == SDL_BUTTON_LEFT);
            } else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                game_flags.left_clicked = !(event.button.button == SDL_BUTTON_LEFT);
            }
        }

        renderer.clearBatches();

        if (!game_flags.main_menu) {
            if (!game_flags.pause_menu) {
                float target_move_dir = 0.0f;
                if (game_flags.moving_right) target_move_dir += 1.0f;
                if (game_flags.moving_left) target_move_dir -= 1.0f;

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

                if (
                    (game_flags.jumped && !game_flags.double_jumped) &&
                    (game_flags.jump_pressed && !game_flags.jump_held) &&
                    now - game_flags.last_jump < 0.2 &&
                    player.velocity.x != 0.0f
                ) {
                    player.velocity.x += (player.velocity.x > 0.0f) ? 3.0f: -3.0f;
                }

                Uint8 collision_flags = COLLIDE_NONE;
                player.collider.x += player.velocity.x * delta;

                collision_flags |= loaded_level.collision_map.collideX(player.collider, player.velocity);

                if (collision_flags & (COLLIDE_LEFT | COLLIDE_RIGHT)) {
                    player.velocity.x = 0.0f;
                }

                player.collider.y += player.velocity.y * delta;
                collision_flags |= loaded_level.collision_map.collideY(player.collider, player.velocity);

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

                    game_flags.grounded_last_frame = true;

                    game_flags.jumped = false;
                    game_flags.double_jumped = false;
                } else {
                    player.velocity.y -= 8.16f * delta;

                    if (game_flags.grounded_last_frame && !game_flags.jumped) {
                        game_flags.player_fell_off_time = now;
                    }
                    game_flags.grounded_last_frame = false;
                }
                
                if ((collision_flags & COLLIDE_TOP) && player.velocity.y > 0.0f) {
                    player.velocity.y = 0.0f;
                }

                bool can_jump = !game_flags.jumped && (collide_bottom || (now - game_flags.player_fell_off_time < 0.1f));
                bool can_double_jump = !can_jump && !game_flags.double_jumped;

                if (
                    (game_flags.jump_pressed && !game_flags.jump_held) &&
                    (can_jump || can_double_jump)
                ) {
                    if (can_jump)  {
                        game_flags.jumped = true;
                    } else {
                        game_flags.double_jumped = true;
                    }
                    player.velocity.y = 2.85f;

                    game_flags.jump_held = true;

                    game_flags.last_jump = now;
                }

                player_cam.update(player, delta);
            }

            // Player
            if (player.velocity.x == 0.0f && player_animator.current_anim_name != "idle") {
                player_animator.start_anim("idle", now);
            } else if (player.velocity.x != 0.0f && player_animator.current_anim_name != "walk") {
                player_animator.start_anim("walk", now);
            }

            player_animator.update(now);

            player_animator.draw(
                1,
                glm::vec2(player.collider.x, player.collider.y),
                glm::vec2(0.1),
                player.velocity.x < 0.0f,
                0,
                renderer,
                player_cam
            );
                
            loaded_level.pickup_map.checkPickupCollision(player, game_flags.w_pressed, audio_player);

            float pixel_size = 2.0f / static_cast<float>(window_height);

            loaded_level.pickup_map.draw(renderer, player_cam);
            loaded_level.tilemap.draw(pixel_size, renderer, player_cam);

            font.drawText(
                3,
                0,
                "Coins: " + std::to_string(player.coins),
                glm::vec2(0.0f, 0.9f),
                POS_CENTER,
                0,
                0,
                0,
                0.125f,
                renderer
            );
        } else {
            GLubyte color = (collidePoint({-0.4f, -0.1f, 0.8f, 0.2f}, game_flags.normalized_mouse_pos)) ? 120: 180;
            if (color == 120 && game_flags.left_clicked) {
                game_flags.main_menu = false;
            }
            renderer.drawQuad(2, 0, 0, -0.4f, -0.1f, 0.8f, 0.2f, 0.0f, 0.0f, 1.0f, 1.0f, color, color, color);
            font.drawText(
                3,
                0,
                "Main Menu",
                glm::vec2(0.0f, 0.5f),
                POS_CENTER,
                ((SDL_cos(now) + 1.0) * 127.5),
                ((SDL_sin(now) + 1.0) * 127.5),
                ((SDL_cos(now + (SDL_PI_D / 2.0)) + 1.0) * 127.5),
                0.125f,
                renderer
            );
            font.drawText(
                3,
                0,
                "Play",
                glm::vec2(0.0f),
                POS_CENTER,
                20,
                20,
                20,
                0.125f,
                renderer
            );
        }

        // Batch a draw call for every different texture
        renderer.drawBatches();

        // Swap framebuffer
        SDL_GL_SwapWindow(window);
    }

    renderer.cleanup();
    audio_player.destroy();
}

void Engine::loadTexture(const std::string &tex_path) {
    renderer.loadTexture(tex_path);
}

void Engine::loadShader(const std::string &vs_path, const std::string &fs_path) {
    renderer.loadShader(vs_path, fs_path);
}

int Engine::getNumLoadedTextures() {
    return renderer.getNumTextures();
}

glm::vec2 Engine::getWindowSize() {
    return glm::vec2(window_width, window_height);
}