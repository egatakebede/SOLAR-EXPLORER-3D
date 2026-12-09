#version 330 core
// The Sun gives off light, so it is drawn flat and bright instead of being lit.
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform vec3 uColor;
uniform vec3 uViewPos;

out vec4 FragColor;

void main() {
    // Slightly brighter in the middle, so the Sun does not look like a flat disc.
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);
    float facing = max(dot(N, V), 0.0);
    FragColor = vec4(uColor * (0.75 + 0.45 * facing), 1.0);
}
