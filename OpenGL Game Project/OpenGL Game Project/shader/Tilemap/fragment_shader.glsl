#version 330

uniform sampler2D tileTexture;

in vec2 texCoord;
out vec4 fragColor;

void main() {
    fragColor = texture(tileTexture, texCoord);
}