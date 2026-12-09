#include "Mesh.h"

#include <cmath>
#include <vector>

Mesh Mesh::sphere(int sectors, int stacks) {
    const float PI = 3.14159265358979f;
    std::vector<float> v;
    std::vector<unsigned int> idx;

    // Vertices: one ring per stack, from the north pole (y = 1) to the south pole.
    // The first and last vertex of every ring share a position but differ in u,
    // so the texture wraps cleanly later on.
    for (int i = 0; i <= stacks; ++i) {
        float t = (float)i / stacks;
        float phi = PI * t;  // 0 at the north pole, PI at the south pole
        float y = std::cos(phi);
        float r = std::sin(phi);
        for (int j = 0; j <= sectors; ++j) {
            float s = (float)j / sectors;
            float theta = 2.0f * PI * s;
            float x = r * std::cos(theta);
            float z = r * std::sin(theta);
            // On a unit sphere the normal equals the position.
            v.insert(v.end(), {x, y, z, x, y, z, s, t});
        }
    }

    const int ring = sectors + 1;
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < sectors; ++j) {
            unsigned int a = i * ring + j;
            unsigned int b = a + ring;
            idx.insert(idx.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
    }

    Mesh m;
    m.indexCount_ = (GLsizei)idx.size();
    glGenVertexArrays(1, &m.vao_);
    glGenBuffers(1, &m.vbo_);
    glGenBuffers(1, &m.ebo_);

    glBindVertexArray(m.vao_);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo_);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * sizeof(unsigned int), idx.data(),
                 GL_STATIC_DRAW);

    const GLsizei stride = 8 * sizeof(float);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glBindVertexArray(0);
    return m;
}

Mesh Mesh::ring(float innerRadius, float outerRadius, int segments) {
    std::vector<float> v;
    std::vector<unsigned int> idx;
    const float PI = 3.14159265358979f;
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * PI * (float)i / segments;
        float c = std::cos(angle);
        float s = std::sin(angle);
        v.insert(v.end(), {innerRadius * c, 0.0f, innerRadius * s,
                           0.0f, 1.0f, 0.0f, (float)i / segments, 0.0f});
        v.insert(v.end(), {outerRadius * c, 0.0f, outerRadius * s,
                           0.0f, 1.0f, 0.0f, (float)i / segments, 1.0f});
    }
    for (int i = 0; i < segments; ++i) {
        unsigned int a = i * 2;
        idx.insert(idx.end(), {a, a + 1, a + 2, a + 1, a + 3, a + 2});
    }

    Mesh m;
    m.indexCount_ = (GLsizei)idx.size();
    glGenVertexArrays(1, &m.vao_);
    glGenBuffers(1, &m.vbo_);
    glGenBuffers(1, &m.ebo_);
    glBindVertexArray(m.vao_);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo_);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * sizeof(unsigned int), idx.data(), GL_STATIC_DRAW);
    const GLsizei stride = 8 * sizeof(float);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glBindVertexArray(0);
    return m;
}

void Mesh::draw() const {
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::destroy() {
    glDeleteBuffers(1, &ebo_);
    glDeleteBuffers(1, &vbo_);
    glDeleteVertexArrays(1, &vao_);
    vao_ = vbo_ = ebo_ = 0;
}
