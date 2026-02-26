#version 450 core

layout(points) in;
layout(triangle_strip, max_vertices = 60) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int samplesProfile;
uniform int samplesRotate;

out vec2 gs_uv;
out vec3 gs_worldPos;
out vec3 gs_normal;

vec2 profileCurve(float t)
{
    float u = 1.0 - t;

    float x =
        u*u*u * 0.10 +
        3*u*u*t * 0.70 +
        3*u*t*t * 0.12 +
        t*t*t * 0.40;

    float y = t;
    return vec2(x, y);
}

void main()
{
    int N = 4;
    int M = 4;

    float tileU = 2.0;
    float tileV = 1.0;

    mat3 Nmat = mat3(transpose(inverse(Model)));

    for (int i = 0; i < N; i++)
    {
        float t0 = float(i) / float(N);
        float t1 = float(i + 1) / float(N);

        vec2 C0 = profileCurve(t0);
        vec2 C1 = profileCurve(t1);

        for (int j = 0; j <= M; j++)
        {
            float u = float(j) / float(M);
            float ang = 2.0 * 3.141592 * u;

            float ca = cos(ang);
            float sa = sin(ang);

            vec3 P0 = vec3(C0.x * ca, C0.y, C0.x * sa);
            vec3 P1 = vec3(C1.x * ca, C1.y, C1.x * sa);

            vec3 Tt = normalize(P1 - P0);
            vec3 Tr = normalize(vec3(-sa, 0, ca));
            vec3 Nrm = normalize(cross(Tr, Tt));

            vec4 w0 = Model * vec4(P0, 1);
            vec4 w1 = Model * vec4(P1, 1);

            gs_uv = vec2(u * tileU, t0 * tileV);
            gs_worldPos = w0.xyz;
            gs_normal = normalize(Nmat * Nrm);
            gl_Position = Projection * View * w0;
            EmitVertex();

            gs_uv = vec2(u * tileU, t1 * tileV);
            gs_worldPos = w1.xyz;
            gs_normal = normalize(Nmat * Nrm);
            gl_Position = Projection * View * w1;
            EmitVertex();
        }

        EndPrimitive();
    }
}
