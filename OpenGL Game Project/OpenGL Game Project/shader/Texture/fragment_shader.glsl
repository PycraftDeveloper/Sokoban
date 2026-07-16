in vec2 vUV;
out vec4 FragColor;

uniform sampler2D tex;
uniform float Fade;

void main()
{
    vec4 color = texture(tex, vUV) * Fade;
    if (color.a < 0.1) {
        discard;
    }
    FragColor = color;
}