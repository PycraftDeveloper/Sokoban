#version 330

layout(location = 0) in vec2 in_position;

uniform mat4 OrthDisplayProj;

void main() {
    gl_Position = OrthDisplayProj * vec4(in_position.xy, 0.0, 1.0);
}