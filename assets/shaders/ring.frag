#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform vec3 uLightPos;
uniform vec3 uViewPos;
out vec4 FragColor;

void main() {
    float bands = 0.72 + 0.28 * cos(vUV.x * 90.0);
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    float diff = max(dot(N, L), 0.0);
    FragColor = vec4(vec3(0.78, 0.70, 0.52) * bands * (0.35 + diff), 0.72);
}
