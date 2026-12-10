#version 330 core
in vec2 vUV;
uniform sampler2D uImage;
out vec4 FragColor;

void main() {
    vec3 color = texture(uImage, vUV).rgb;
    float brightness = max(max(color.r, color.g), color.b);
    FragColor = vec4(brightness > 0.9 ? color : vec3(0.0), 1.0);
}
