#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <string>

// Compiles a vertex + fragment shader pair from assets/shaders and sets uniforms.
class Shader {
public:
    Shader() = default;
    // Throws std::runtime_error with the compiler log if anything fails.
    Shader(const std::string& vertexFile, const std::string& fragmentFile);

    void use() const { glUseProgram(program_); }

    void setInt(const char* name, int v) const;
    void setFloat(const char* name, float v) const;
    void setVec3(const char* name, const glm::vec3& v) const;
    void setMat3(const char* name, const glm::mat3& m) const;
    void setMat4(const char* name, const glm::mat4& m) const;

private:
    GLuint program_ = 0;
};

// Finds a file under assets/ (next to the program first, then the source folder).
std::string findAsset(const std::string& relativePath);
