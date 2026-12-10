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
uniform int uHasTexture;
uniform sampler2D uTexture;
uniform sampler2D uCloudTexture;
uniform int uAmbientEnabled;
uniform int uDiffuseEnabled;
uniform int uSpecularEnabled;
uniform int uCityLights;
uniform int uEclipseEnabled;
uniform vec3 uOccluderPos;
uniform float uOccluderRadius;

out vec4 FragColor;

void main() {
    vec3 base = uColor;
    if (uHasTexture == 1) {
        base = texture(uTexture, vUV).rgb;
    } else if (uChecker == 1) {
        float c = mod(floor(vUV.x * 16.0) + floor(vUV.y * 8.0), 2.0);
        base *= mix(0.65, 1.0, c);
    }
    if (uClouds == 1) {
        float cloud = texture(uCloudTexture, vUV).r;
        base = mix(base, vec3(0.96), smoothstep(0.28, 0.78, cloud) * 0.72);
    }

    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 H = normalize(L + V);

    float diff = uDiffuseEnabled == 1 ? max(dot(N, L), 0.0) : 0.0;
    if (uEclipseEnabled == 1 && diff > 0.0) {
        vec3 toOccluder = uOccluderPos - vWorldPos;
        float alongLightRay = dot(toOccluder, L);
        float lightDistance = length(uLightPos - vWorldPos);
        if (alongLightRay > 0.0 && alongLightRay < lightDistance) {
            float rayDistance = length(toOccluder - alongLightRay * L);
            float shadow = 1.0 - smoothstep(uOccluderRadius * 0.85,
                                            uOccluderRadius * 1.15,
                                            rayDistance);
            diff *= 1.0 - shadow;
        }
    }
    float spec = uSpecularEnabled == 1 && diff > 0.0
                     ? pow(max(dot(N, H), 0.0), 32.0)
                     : 0.0;

    float ambient = uAmbientEnabled == 1 ? uAmbient : 0.0;
    vec3 color = base * (ambient + diff) + vec3(0.25) * spec;
    if (uCityLights == 1) {
        vec2 grid = vUV * vec2(180.0, 90.0);
        vec2 cell = floor(grid);
        vec2 local = fract(grid);
        float seed = fract(sin(dot(cell, vec2(127.1, 311.7))) * 43758.5453);
        vec2 offset = vec2(fract(seed * 19.19), fract(seed * 73.73));
        float radius = mix(0.07, 0.19, fract(seed * 51.7));
        float city = (1.0 - smoothstep(radius * 0.55, radius, length(local - offset))) *
                     step(0.79, seed);
        float night = 1.0 - smoothstep(-0.12, 0.08, dot(normalize(vNormal), normalize(uLightPos - vWorldPos)));
        color += vec3(1.0, 0.53, 0.16) * city * night * 1.7;
    }
    FragColor = vec4(color, 1.0);
}
