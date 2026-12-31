#ifndef ENGINE_H
#define ENGINE_H

#include "SDL3/SDL.h"

#include "SDL3/SDL_video.h"
#include "player.h"
#include "camera.h"
#include "renderer.h"
#include "font.h"
#include "level.h"
#include "animation.h"
#include "audio.h"

class Engine {
public:
    Engine() = default;
    ~Engine();

    bool init();
    void run();

    void loadTexture(const std::string &tex_path);
    int getNumLoadedTextures();

    void loadShader(const std::string &vs_path, const std::string &fs_path);

    glm::vec2 getWindowSize();
private:
    struct GameFlags {
        bool w_pressed;

        bool jump_pressed, jump_held;
        bool jumped, double_jumped;
        double last_jump;

        bool moving_right, moving_left;

        bool left_clicked;

        double player_fell_off_time;
        bool grounded_last_frame;

        glm::vec2 normalized_mouse_pos;

        bool main_menu, pause_menu;

        bool running;

        double last_frame;
        double five_seconds_ago;
    };

    GameFlags game_flags;

    Uint32 window_width, window_height;
    double aspect_ratio;

    SDL_Window* window;
    SDL_GLContext context;

    AudioPlayer audio_player;
    
    Renderer renderer;
    Font font;

    Level loaded_level;
    
    Animator player_animator;
    Camera player_cam;
    Player player;
};

#endif