#version 450 core

layout(points) in;
layout(triangle_strip, max_vertices = 156) out;

out vec2 gs_uv;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform vec3 size;
uniform int curveSamples;

vec3 bezierProfile(float t, float h)
{
    float u = 1.0 - t;

    float y =
        u*u*u*0.0 +
        3*u*u*t*(0.3*h) +
        3*u*t*t*(0.7*h) +
        t*t*t*(h);

    float x =
        u*u*u*0.0 +
        3*u*u*t*(0.15*h) +
        3*u*t*t*(0.10*h) +
        t*t*t*(0.00*h);

    return vec3(x, y, 0);
}

vec3 rotateY(vec3 p, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    return vec3(
        p.x * c + p.z * s,
        p.y,
        -p.x * s + p.z * c
    );
}

void emitTranslatedSide(vec3 origin, vec3 slideDir)
{
    int N = min(curveSamples, 16);

    float tileU = 1.0;
    float tileV = 1.0;

    for (int i = 0; i <= N; i++)
    {
        float t = float(i) / float(N);

        vec3 B = bezierProfile(t, size.y);

        vec3 P0 = origin + B;
        vec3 P1 = origin + B + slideDir;

        
        gs_uv = vec2(0.0, t * tileV);
        gl_Position = Projection * View * Model * vec4(P0, 1);
        EmitVertex();

        
        gs_uv = vec2(tileU, t * tileV);
        gl_Position = Projection * View * Model * vec4(P1, 1);
        EmitVertex();
    }
    EndPrimitive();
}

void emitCap(float y)
{
    float L = size.x * 0.5;
    float W = size.z * 0.5;

    vec3 A = vec3(-L, y, -W);
    vec3 B = vec3(+L, y, -W);
    vec3 C = vec3(+L, y, +W);
    vec3 D = vec3(-L, y, +W);

    float U_MAX = 1.0;
    float V_MAX = 1.0;

    gs_uv = vec2(0.0, 0.0);
    gl_Position = Projection * View * Model * vec4(A,1); EmitVertex();

    gs_uv = vec2(U_MAX, 0.0);
    gl_Position = Projection * View * Model * vec4(B,1); EmitVertex();

    gs_uv = vec2(U_MAX, V_MAX);
    gl_Position = Projection * View * Model * vec4(C,1); EmitVertex();
    EndPrimitive();

    
    gs_uv = vec2(U_MAX, V_MAX);
    gl_Position = Projection * View * Model * vec4(C,1); EmitVertex();

    gs_uv = vec2(0.0, V_MAX);
    gl_Position = Projection * View * Model * vec4(D,1); EmitVertex();

    gs_uv = vec2(0.0, 0.0);
    gl_Position = Projection * View * Model * vec4(A,1); EmitVertex();
    EndPrimitive();
}

void main()
{
    float L = size.x * 0.5;
    float W = size.z * 0.5;

    vec3 front = vec3(-L, 0, -W);
    vec3 right = vec3(+L, 0, -W);
    vec3 back  = vec3(+L, 0, +W);
    vec3 left  = vec3(-L, 0, +W);

    vec3 dirX = vec3(size.x, 0, 0);
    vec3 dirZ = vec3(0, 0, size.z);

    emitTranslatedSide(front,  dirX);
    emitTranslatedSide(right,  dirZ);
    emitTranslatedSide(back,  -dirX);
    emitTranslatedSide(left,  -dirZ);

    emitCap(0);
    emitCap(size.y);
}
