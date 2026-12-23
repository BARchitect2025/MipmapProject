#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/gl.h"

#include <string>

class Texture {
public:
    GLuint ID;

    Texture(const std::string &path);
    Texture(const GLubyte* data, GLuint width, GLuint height);

    void destroy();
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture &&other) noexcept;
    Texture& operator=(Texture &&other) noexcept;

    void bind(GLuint slot = 0) const;
    void unbind() const;
};

#endif
