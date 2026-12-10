#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include "Screenshot.h"

#include <glad/gl.h>

#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

std::string saveScreenshot(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw std::runtime_error("Cannot save screenshot for an empty framebuffer.");
    }

    std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadBuffer(GL_BACK);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    glPixelStorei(GL_PACK_ALIGNMENT, 4);

    for (int y = 0; y < height / 2; ++y) {
        const size_t top = static_cast<size_t>(y) * width * 3;
        const size_t bottom = static_cast<size_t>(height - 1 - y) * width * 3;
        for (size_t x = 0; x < static_cast<size_t>(width) * 3; ++x) {
            std::swap(pixels[top + x], pixels[bottom + x]);
        }
    }

    const auto now = std::chrono::system_clock::now();
    const auto stamp = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &stamp);
#else
    localtime_r(&stamp, &localTime);
#endif
    std::ostringstream name;
    name << "screenshots/solar-explorer-" << std::put_time(&localTime, "%Y%m%d-%H%M%S")
         << ".png";
    std::filesystem::create_directories("screenshots");
    if (!stbi_write_png(name.str().c_str(), width, height, 3, pixels.data(), width * 3)) {
        throw std::runtime_error("Could not write screenshot to " + name.str());
    }
    return name.str();
}
