#pragma once

#include <glad/gl.h>

#include <string>
#include <unordered_map>

class TextureManager {
public:
    void load(const std::string& key, const std::string& assetPath);
    void bind(const std::string& key, GLuint unit = 0) const;
    void shutdown();

private:
    std::unordered_map<std::string, GLuint> textures_;
};
