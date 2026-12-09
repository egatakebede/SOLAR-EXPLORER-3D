#version 330 core
// Phong lighting from a point light at the Sun.
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform vec3 uColor;
uniform vec3 uLightPos;   // world position of the Sun
uniform vec3 uViewPos;    // world position of the camera
uniform float uAmbient;   // small, so the night side stays faintly visible
uniform int uChecker;     // 1 = draw a checker pattern so spin is visible before textures exist
uniform int uClouds;      // 1 = add procedural cloud bands for Earth

out vec4 FragColor;

void main() {
    vec3 base = uColor;
    if (uChecker == 1) {
        float c = mod(floor(vUV.x * 16.0) + floor(vUV.y * 8.0), 2.0);
        base *= mix(0.65, 1.0, c);
    }
    if (uClouds == 1) {
        float bands = sin(vUV.y * 90.0 + sin(vUV.x * 18.0) * 2.0);
        float swirl = sin((vUV.x + vUV.y * 0.35) * 50.0);
        float cloud = smoothstep(0.35, 0.95, bands * 0.55 + swirl * 0.45);
        base = mix(base, vec3(0.95), cloud * 0.38);
    }

    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 H = normalize(L + V);

    float diff = max(dot(N, L), 0.0);
    float spec = diff > 0.0 ? pow(max(dot(N, H), 0.0), 32.0) : 0.0;

    vec3 color = base * (uAmbient + diff) + vec3(0.25) * spec;
    FragColor = vec4(color, 1.0);
}
