#version 330

layout(location = 0) in vec2 in_position;

uniform mat4 OrthDisplayProj;
uniform mat4 TransformMatrix;

void main() {
    gl_Position = OrthDisplayProj * TransformMatrix * vec4(in_position.xy, 0.0, 1.0);
}