#version 450 core

layout(points) in;
layout(triangle_strip, max_vertices = 180) out;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform float height;
uniform int samplesProfile;
uniform int samplesRotate;
uniform float scaleWidth;

out vec3 gs_normal;
out vec3 gs_worldPos;

vec3 bez(float t)
{
    float u = 1.0 - t;

    float y = t * height;

    float x =
        u*u*u * 0.05 +
        3*u*u*t * 0.05 +
        3*u*t*t * 0.05 +
        t*t*t   * 0.05;

    return vec3(x, y, 0.0);
}


void main()
{
    int Nv = min(samplesProfile, 20);
    int Nh = min(samplesRotate, 20);

    for (int i = 0; i < Nv; i++)
    {
        float t0 = float(i) / Nv;
        float t1 = float(i + 1) / Nv;

        vec3 B0 = bez(t0);
        vec3 B1 = bez(t1);

        for (int j = 0; j <= Nh; j++)
        {
            float ang = 3.14159 * (float(j) / Nh);
            float cx = cos(ang);
            float cz = sin(ang);

          
            vec3 P0 = vec3(cx * B0.x, B0.y, cz * B0.x);
            vec3 P1 = vec3(cx * B1.x, B1.y, cz * B1.x);

            P0.x *= 0.2;
            P1.x *= 0.2;

            P0 *= scaleWidth;
            P1 *= scaleWidth;

            
            float scaleWidth = 17.0;
            float scaleHeight = 1.4;

            P0.x *= scaleWidth;
            P1.x *= scaleWidth;

            vec3 Tv = normalize(B1 - B0);      
            vec3 Tr = normalize(vec3(-cz, 0, cx));
            vec3 N = normalize(cross(Tr, Tv));

            vec4 w0 = Model * vec4(P0, 1);
            vec4 w1 = Model * vec4(P1, 1);

            gs_worldPos = w0.xyz;
            gs_normal = normalize(mat3(transpose(inverse(Model))) * N);
            gl_Position = Projection * View * w0;
            EmitVertex();

            gs_worldPos = w1.xyz;
            gs_normal = normalize(mat3(transpose(inverse(Model))) * N);
            gl_Position = Projection * View * w1;
            EmitVertex();
        }

        EndPrimitive();
    }
}
