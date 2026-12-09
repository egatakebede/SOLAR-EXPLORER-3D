#pragma once
#include <glad/gl.h>

// A triangle mesh on the GPU. Vertex layout: position(3), normal(3), uv(2).
class Mesh {
public:
    Mesh() = default;

    // Unit-radius sphere. More segments = smoother. UVs wrap once around.
    static Mesh sphere(int sectors = 64, int stacks = 32);
    static Mesh ring(float innerRadius, float outerRadius, int segments = 128);

    void draw() const;
    void destroy();

private:
    GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;
    GLsizei indexCount_ = 0;
};
