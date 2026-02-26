#version 430

layout(location = 0) in vec3 v_position;

uniform mat4 Model;
uniform vec3 generator_position;
uniform float deltaTime;

out float vert_lifetime;
out float vert_iLifetime;

struct Particle
{
    vec4 position;
    vec4 speed;
    vec4 initialPos;
    vec4 initialSpeed;
    float delay;
    float initialDelay;
    float lifetime;
    float initialLifetime;
};

layout(std430, binding = 0) buffer particles {
    Particle data[];
};

float rand(vec2 co)
{
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    Particle p = data[gl_VertexID];

    float dt = deltaTime;

    vec3 gravity = vec3(0, -9.8, 0);

    p.position.xyz += p.speed.xyz * dt;
    p.speed.xyz    += gravity * dt;

    if (p.speed.y <= 0.0 && p.initialSpeed.y > 0.0)
    {
        float rx = rand(vec2(gl_VertexID, 0.1)) - 0.5;
        float ry = rand(vec2(gl_VertexID, 0.7));
        float rz = rand(vec2(gl_VertexID, 0.3)) - 0.5;

        vec3 dir = normalize(vec3(rx, ry, rz));

        float power = 5.0 + rand(vec2(gl_VertexID, 0.9)) * 6.0;

        p.speed = vec4(dir * power, 0.0);

        p.initialSpeed.y = -1.0;
    }

    p.lifetime -= dt;

    if (p.lifetime <= 0.0)
    {
        p.position = p.initialPos;
        p.speed    = p.initialSpeed;
        p.lifetime = p.initialLifetime;
    }

    data[gl_VertexID] = p;

    gl_Position = Model * vec4(p.position.xyz + generator_position, 1.0);

    vert_lifetime  = p.lifetime;
    vert_iLifetime = p.initialLifetime;
}
