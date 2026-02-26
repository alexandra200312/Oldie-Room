#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 156) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int num_vertical;        
uniform int no_of_instances;     
uniform vec3 legOffset;

in float vs_u[];

out vec3 gs_normal;
out vec2 gs_uv;
out vec3 gs_worldPos;

vec3 control_p0 = vec3(0.10, 0.0, 0.0);
vec3 control_p1 = vec3(0.10, 0.25, 0.0);
vec3 control_p2 = vec3(0.07, 0.50, 0.0);
vec3 control_p3 = vec3(0.07, 0.70, 0.0);

vec3 bezier(float t)
{
    return  control_p0 * pow((1 - t), 3) +
            control_p1 * 3 * t * pow((1 - t), 2) +
            control_p2 * 3 * pow(t, 2) * (1 - t) +
            control_p3 * pow(t, 3);
}

vec3 rotateY(vec3 p, float theta)
{
    float x = p.x * cos(theta) - p.z * sin(theta);
    float z = p.x * sin(theta) + p.z * cos(theta);
    return vec3(x, p.y, z);
}

void main()
{
    float U = vs_u[0];

    if (no_of_instances <= 1) return;

    float delta = 1.0 / float(no_of_instances - 1);
    float U_next = clamp(U + delta, 0.0, 1.0);

    vec3 P0 = bezier(U);
    vec3 P1 = bezier(U_next);

    for (int j = 0; j <= num_vertical; j++)
    {
        float v = float(j) / float(num_vertical);
        float theta = v * 6.2831853;

        vec3 V0 = rotateY(P0, theta) + legOffset;
        vec3 V1 = rotateY(P1, theta) + legOffset;

        vec3 N = normalize(vec3(V0.x, 0.0, V0.z));

        gs_normal   = N;
        gs_worldPos = V0;
        gs_uv       = vec2(U, v);

        gl_Position = Projection * View * Model * vec4(V0, 1.0);
        EmitVertex();

        gs_normal   = N;
        gs_worldPos = V1;
        gs_uv       = vec2(U_next, v);

        gl_Position = Projection * View * Model * vec4(V1, 1.0);
        EmitVertex();
    }

    EndPrimitive();
}
