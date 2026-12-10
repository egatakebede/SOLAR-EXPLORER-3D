#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform vec3 uLightPos;
uniform vec3 uViewPos;
uniform sampler2D uRingTexture;
out vec4 FragColor;

void main() {
    vec4 ring = texture(uRingTexture, vUV);
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    float diff = max(dot(N, L), 0.0);
    FragColor = vec4(ring.rgb * (0.35 + diff), ring.a);
}
