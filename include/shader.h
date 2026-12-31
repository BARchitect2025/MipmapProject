#ifndef SHADER_H
#define SHADER_H

#include "glad/gl.h"

#include "glm/ext/matrix_float2x2.hpp"
#include "glm/ext/matrix_float3x3.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"

#include <initializer_list>
#include <span>
#include <string>
#include <unordered_map>

class Shader {
public:
    GLuint ID;

    Shader(const std::string &vertexPath, const std::string &fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader &&other) noexcept;

    Shader& operator=(Shader &&other) noexcept;

    void use() const;

    void loadUniforms(const std::string names[], int numUniforms);

    void setBool(GLint loc, bool val) const;
    void setInt(GLint loc, int val) const;
    void setFloat(GLint loc, float val) const;
    void setVec2(GLint loc, const glm::vec2 &val) const;
    void setVec2(GLint loc, float x, float y) const;
    void setVec3(GLint loc, const glm::vec3 &val) const;
    void setVec3(GLint loc, float x, float y, float z) const;
    void setVec4(GLint loc, const glm::vec4 &val) const;
    void setVec4(GLint loc, float x, float y, float z, float w) const;
    void setMat2(GLint loc, const glm::mat2 &mat) const;
    void setMat3(GLint loc, const glm::mat3 &mat) const;
    void setMat4(GLint loc, const glm::mat4 &mat) const;

    // Returns a map of shader uniform locatiosn
    std::unordered_map<std::string, GLint> getUniformLocations(std::span<const std::string> uniformNames) const;
    std::unordered_map<std::string, GLint> getUniformLocations(std::initializer_list<const std::string> uniformNames) const;

private:
    void checkCompileErrors(GLuint shader, std::string type);
};

#endif
