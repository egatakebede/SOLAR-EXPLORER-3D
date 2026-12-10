#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "TextureManager.h"

#include "Shader.h"

#include <stdexcept>
#include <string>

void TextureManager::load(const std::string& key, const std::string& assetPath) {
    if (textures_.find(key) != textures_.end()) return;

    const std::string path = findAsset(assetPath);
    int width = 0;
    int height = 0;
    int channels = 0;
    stbi_set_flip_vertically_on_load(1);
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!pixels) {
        throw std::runtime_error("Could not load texture " + path + ": " +
                                 stbi_failure_reason());
    }

    GLenum format = GL_RGB;
    GLenum internalFormat = GL_RGB8;
    if (channels == 1) {
        format = GL_RED;
        internalFormat = GL_R8;
    } else if (channels == 2) {
        format = GL_RG;
        internalFormat = GL_RG8;
    } else if (channels == 4) {
        format = GL_RGBA;
        internalFormat = GL_RGBA8;
    } else if (channels != 3) {
        stbi_image_free(pixels);
        throw std::runtime_error("Unsupported channel count in texture " + path);
    }

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(internalFormat), width, height,
                 0, format, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(pixels);

    textures_.emplace(key, texture);
}

void TextureManager::bind(const std::string& key, GLuint unit) const {
    const auto it = textures_.find(key);
    if (it == textures_.end()) {
        throw std::runtime_error("Texture is not loaded: " + key);
    }
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, it->second);
}

void TextureManager::shutdown() {
    for (const auto& entry : textures_) {
        glDeleteTextures(1, &entry.second);
    }
    textures_.clear();
}
