#version 450 core

layout(location = 0) in vec3 inPos;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

out vec3 fragPos;

void main()
{
    vec4 world = Model * vec4(inPos, 1.0);
    fragPos = world.xyz;
    gl_Position = Projection * View * world;
}
