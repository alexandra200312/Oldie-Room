#version 450 core

layout(location = 0) in vec3 in_pos;
layout(location = 1) in float in_u;

out float vs_u;

void main() 
{ 
	vs_u = in_u;
	gl_Position = vec4(in_pos, 1.0);
}
