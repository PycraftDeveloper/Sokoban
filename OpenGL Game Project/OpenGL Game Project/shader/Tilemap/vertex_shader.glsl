#version 330

layout(location = 0) in vec2 in_position;
layout(location = 1) in vec2 in_texcoord;

uniform mat4 OrthDisplayProj;

out vec2 texCoord;

void main() {
    gl_Position = OrthDisplayProj * vec4(in_position.xy, 0.0, 1.0);

    texCoord = in_texcoord;
}