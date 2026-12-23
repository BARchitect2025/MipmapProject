#include "texture.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_surface.h"

Texture::Texture(const std::string &path) {
    // Load bmp texture
    SDL_Surface* loadedSurface = SDL_LoadPNG(path.c_str());
    if (!loadedSurface) {
        SDL_Log("Failed to load image: %s", SDL_GetError());
        ID = 0;
        return;
    }

    // Change format to RGBA32
    SDL_Surface* formattedSurface = SDL_ConvertSurface(loadedSurface, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(loadedSurface);

    if (!formattedSurface) {
        SDL_Log("Failed to convert image to RGBA32: %s", SDL_GetError());
        ID = 0;
        return;
    }

    // Flip image because bmps store them upside down
    if (!SDL_FlipSurface(formattedSurface, SDL_FLIP_VERTICAL)) {
        SDL_Log("Failed to flip image: %s", SDL_GetError());
        SDL_DestroySurface(formattedSurface);
        ID = 0;
        return;
    }

    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        formattedSurface->w,
        formattedSurface->h,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        formattedSurface->pixels
    );
    glGenerateMipmap(GL_TEXTURE_2D);

    SDL_DestroySurface(formattedSurface);
}

Texture::Texture(const GLubyte* data, GLuint width, GLuint height) {
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );

    glGenerateMipmap(GL_TEXTURE_2D);
}

Texture::Texture(Texture &&other) noexcept : ID(other.ID) {
    other.ID = 0;
}

Texture& Texture::operator=(Texture &&other) noexcept {
    if (this != &other) {
        this->destroy();
        ID = other.ID;
        other.ID = 0;
    }
    return *this;
}

void Texture::destroy() {
    glDeleteTextures(1, &ID);
}

Texture::~Texture() {
    glDeleteTextures(1, &ID);
}

void Texture::bind(GLuint slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}
