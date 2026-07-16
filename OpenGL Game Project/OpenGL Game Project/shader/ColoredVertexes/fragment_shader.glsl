in vec2 vUV;
out vec4 FragColor;

uniform vec3 topLeft;
uniform vec3 topRight;
uniform vec3 bottomLeft;
uniform vec3 bottomRight;

void main() {
    vec3 top = mix(topLeft, topRight, vUV.x);
    vec3 bottom = mix(bottomLeft, bottomRight, vUV.x);
    FragColor = vec4(mix(bottom, top, vUV.y), 1.0);
}
