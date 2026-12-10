#version 330 core
in vec2 vUV;
uniform sampler2D uImage;
uniform int uHorizontal;
out vec4 FragColor;

void main() {
    vec2 texel = 1.0 / vec2(textureSize(uImage, 0));
    vec2 direction = uHorizontal == 1 ? vec2(texel.x, 0.0) : vec2(0.0, texel.y);
    vec3 color = texture(uImage, vUV).rgb * 0.227027;
    color += texture(uImage, vUV + direction * 1.384615).rgb * 0.316216;
    color += texture(uImage, vUV - direction * 1.384615).rgb * 0.316216;
    color += texture(uImage, vUV + direction * 3.230769).rgb * 0.070270;
    color += texture(uImage, vUV - direction * 3.230769).rgb * 0.070270;
    FragColor = vec4(color, 1.0);
}
