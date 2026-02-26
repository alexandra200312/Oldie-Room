#version 450 core

in vec2 gs_uv;
uniform sampler2D texture_1;

out vec4 FragColor;

void main()
{
    FragColor = texture(texture_1, gs_uv*0.35);
    
}
