#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform vec3 uViewPos;
out vec4 FragColor;

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);
    float rim = 1.0 - max(dot(N, V), 0.0);
    float glow = pow(rim, 3.0);
    FragColor = vec4(0.18, 0.48, 1.0, glow * 0.75);
}
