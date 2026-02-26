#version 430

layout(location = 0) in vec2 texture_coord;

uniform sampler2D texture_1;
uniform vec3 fireworkColor;

layout(location = 0) out vec4 out_color;


void main()
{
    vec3 tex = texture(texture_1, texture_coord).rgb;
    out_color = vec4(tex * fireworkColor, 1.0);
}
