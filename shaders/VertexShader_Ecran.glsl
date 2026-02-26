#version 450 core

layout(location = 0) in vec3 a_pos;

out vec3 vs_pos;

void main()
{
    vs_pos = a_pos;
    gl_Position = vec4(a_pos, 1.0);
}
