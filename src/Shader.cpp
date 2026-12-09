#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#ifndef SOLAR_ASSET_DIR
#define SOLAR_ASSET_DIR "assets"
#endif

static bool fileExists(const std::string& path) {
    std::ifstream f(path);
    return f.good();
}

std::string findAsset(const std::string& relativePath) {
    const std::string candidates[] = {
        "assets/" + relativePath,                          // run from the build folder
        std::string(SOLAR_ASSET_DIR) + "/" + relativePath  // run from anywhere while developing
    };
    for (const auto& c : candidates)
        if (fileExists(c)) return c;
    throw std::runtime_error("Missing asset: " + relativePath +
                             " (looked in ./assets and " + SOLAR_ASSET_DIR + ")");
}

static std::string readFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open " + path);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

static GLuint compile(GLenum type, const std::string& src, const std::string& name) {
    GLuint s = glCreateShader(type);
    const char* c = src.c_str();
    glShaderSource(s, 1, &c, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetShaderiv(s, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len > 1 ? len : 1);
        glGetShaderInfoLog(s, len, nullptr, log.data());
        glDeleteShader(s);
        throw std::runtime_error("Shader compile error in " + name + ":\n" + log.data());
    }
    return s;
}

Shader::Shader(const std::string& vertexFile, const std::string& fragmentFile) {
    const std::string vPath = findAsset("shaders/" + vertexFile);
    const std::string fPath = findAsset("shaders/" + fragmentFile);
    GLuint vs = compile(GL_VERTEX_SHADER, readFile(vPath), vertexFile);
    GLuint fs = compile(GL_FRAGMENT_SHADER, readFile(fPath), fragmentFile);

    program_ = glCreateProgram();
    glAttachShader(program_, vs);
    glAttachShader(program_, fs);
    glLinkProgram(program_);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(program_, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetProgramiv(program_, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len > 1 ? len : 1);
        glGetProgramInfoLog(program_, len, nullptr, log.data());
        throw std::runtime_error(std::string("Shader link error:\n") + log.data());
    }
}

void Shader::setInt(const char* n, int v) const {
    glUniform1i(glGetUniformLocation(program_, n), v);
}
void Shader::setFloat(const char* n, float v) const {
    glUniform1f(glGetUniformLocation(program_, n), v);
}
void Shader::setVec3(const char* n, const glm::vec3& v) const {
    glUniform3fv(glGetUniformLocation(program_, n), 1, glm::value_ptr(v));
}
void Shader::setMat3(const char* n, const glm::mat3& m) const {
    glUniformMatrix3fv(glGetUniformLocation(program_, n), 1, GL_FALSE, glm::value_ptr(m));
}
void Shader::setMat4(const char* n, const glm::mat4& m) const {
    glUniformMatrix4fv(glGetUniformLocation(program_, n), 1, GL_FALSE, glm::value_ptr(m));
}
