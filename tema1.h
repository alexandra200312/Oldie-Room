#pragma once
#pragma once

#include "components/simple_scene.h"
#include "core/gpu/particle_effect.h"


namespace m2
{
    struct Particle
    {
        glm::vec4 position;
        glm::vec4 speed;
        glm::vec4 initialPos;
        glm::vec4 initialSpeed;
        float delay;
        float initialDelay;
        float lifetime;
        float initialLifetime;
    };
    class Tema1 : public gfxc::SimpleScene
    {
    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void RenderMeshInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, int instances, const glm::vec3& color = glm::vec3(1));

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;
        void ResetParticlesFireworks();

    protected:
        std::unordered_map<std::string, Texture2D*> textures;
        glm::vec3 control_p0, control_p1, control_p2, control_p3;
        unsigned int no_of_generated_points;
        float max_translate, max_rotate;

        int operation_surface;   
        int curve_type;  

        int no_of_instances;
        int num_vertical;
        float eps;
        float
            tableLength,
            tableWidth,
            tableHeight;
        

        ParticleEffect<Particle>* particleEffect;
        glm::vec3 fireworkGeneratorPos;
        glm::vec3 fireworkColor;
        float fireworkTimer;



    };
}   // namespace m2
