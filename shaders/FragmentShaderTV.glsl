#version 450 core

in vec3 fragPos;
uniform sampler2D texture_1;

out vec4 FragColor;

void main()
{
    vec2 uv = fragPos.xz * 0.4;

    FragColor = texture(texture_1, uv);
}
