#version 450 core

in vec3 gs_normal;
in vec3 gs_worldPos;

out vec4 FragColor;

void main()
{
    FragColor = vec4(0.2, 0.8, 1.0, 1.0);
}
