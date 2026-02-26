#version 450 core

in vec2 gs_uv;
in vec3 gs_worldPos;
in vec3 gs_normal;

uniform sampler2D texture_1;

uniform vec3 light_position;
uniform vec3 light_direction;
uniform vec3 eye_position;

uniform float spot_inner;
uniform float spot_outer;

uniform float light_flicker;

out vec4 FragColor;

void main()
{
    vec3 N = -normalize(gs_normal);
    vec3 L = normalize(light_position - gs_worldPos);
    vec3 V = normalize(eye_position - gs_worldPos);

    float theta = dot(L, normalize(light_direction));
    float intensity = smoothstep(spot_outer, spot_inner, theta);

    float diff = max(dot(N, L), 0.0) * intensity;

    vec3 color = texture(texture_1, gs_uv * 0.35).rgb;

    vec3 ambient = 0.25 * color;
    vec3 diffuse = diff * color * light_flicker;

    FragColor = vec4(ambient + diffuse, 1.0);
}
