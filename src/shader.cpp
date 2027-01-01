#include "shader.h"

#include "SDL3/SDL_log.h"

#include "glm/ext/vector_float3.hpp"

#include <sstream>
#include <fstream>
#include <unordered_map>

#include "resource.h"

Shader::Shader(const std::string &vs_path, const std::string &fs_path) {
    std::string vs_code;
    std::string fs_code;
    std::ifstream vs_file;
    std::ifstream fs_file;

    vs_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fs_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    // Shader file reading
    try {
        vs_file.open(get_resource_path(vs_path).c_str());
        fs_file.open(get_resource_path(fs_path).c_str());

        std::stringstream vShaderStream, fShaderStream;

        vShaderStream << vs_file.rdbuf();
        fShaderStream << fs_file.rdbuf();

        vs_file.close();
        fs_file.close();

        vs_code = vShaderStream.str();
        fs_code = fShaderStream.str();
    } catch (std::ifstream::failure &e) {
        SDL_Log("Could not read shader file: %s", e.what());
        return;
    }

    // Shader code as c strings
    const char* vShaderCode = vs_code.c_str();
    const char* fShaderCode = fs_code.c_str();

    // Shader ids
    GLuint vertex, fragment;

    // Vertex shader compilation
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, nullptr);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    // Fragment shader compilation
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, nullptr);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");

    // Create and link shader program
    ID = glCreateProgram();
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);
    glLinkProgram(ID);
    checkCompileErrors(ID, "PROGRAM");

    // Delete shaders since we have them in the program now
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::~Shader() {
    glDeleteProgram(ID);
}

Shader::Shader(Shader &&other) noexcept : ID(other.ID) {
    other.ID = 0;
}

Shader& Shader::operator=(Shader &&other) noexcept {
    if (this != &other) {
        glDeleteProgram(ID);
        ID = other.ID;
        other.ID = 0;
    }

    return *this;
}

void Shader::use() const {
    glUseProgram(ID);
}

// Uniform setting functions
void Shader::setBool(GLint loc, bool val) const {
    glUniform1i(loc, val);
}

void Shader::setInt(GLint loc, int val) const {
    glUniform1i(loc, val);
}

void Shader::setFloat(GLint loc, float val) const {
    glUniform1f(loc, val);
}

void Shader::setVec2(GLint loc, const glm::vec2 &val) const {
    glUniform2fv(loc, 1, &val[0]);
}

void Shader::setVec2(GLint loc, float x, float y) const {
    glUniform2f(loc, x, y);
}

void Shader::setVec3(GLint loc, const glm::vec3 &val) const {
    glUniform3fv(loc, 1, &val[0]);
}

void Shader::setVec3(GLint loc, float x, float y, float z) const {
    glUniform3f(loc, x, y, z);
}

void Shader::setVec4(GLint loc, const glm::vec4 &val) const {
    glUniform4fv(loc, 1, &val[0]);
}

void Shader::setVec4(GLint loc, float x, float y, float z, float w) const {
    glUniform4f(loc, x, y, z, w);
}

void Shader::setMat2(GLint loc, const glm::mat2 &mat) const {
    glUniformMatrix2fv(loc, 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat3(GLint loc, const glm::mat3 &mat) const {
    glUniformMatrix3fv(loc, 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat4(GLint loc, const glm::mat4 &mat) const {
    glUniformMatrix4fv(loc, 1, GL_FALSE, &mat[0][0]);
}

std::unordered_map<std::string, GLint> Shader::getUniformLocations(std::span<const std::string> uniformNames) const {
    std::unordered_map<std::string, GLint> uniformLocations;
    uniformLocations.reserve(uniformNames.size());

    for (const std::string &uName: uniformNames) {
        GLint location = glGetUniformLocation(ID, uName.c_str());
        if (location == -1) {
            SDL_Log("Shader uniform of name %s does not exist", uName.c_str());
        }

        uniformLocations[uName] = location;
    }

    return uniformLocations;
}

std::unordered_map<std::string, GLint> Shader::getUniformLocations(std::initializer_list<const std::string> uniformNames) const {
    return getUniformLocations(std::span<const std::string>(uniformNames.begin(), uniformNames.size()));
}

// Shader compile error checker
void Shader::checkCompileErrors(GLuint shader, std::string type) {
    GLint success;
    GLchar infoLog[1024];

    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            SDL_Log("Shader of type: %s", type.c_str());
            SDL_Log("Did not compile: %s", infoLog);
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
            SDL_Log("Shader program linking error: %s", infoLog);
        }
    }
}
