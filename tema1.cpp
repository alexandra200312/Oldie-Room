#include "lab_m2/tema1/tema1.h"

#include <vector>
#include <iostream>

using namespace std;
using namespace m2;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Tema1::Tema1()
{
    no_of_generated_points = 0;

    max_translate = max_rotate = 0.f;
    control_p0 = control_p1 = control_p2 = control_p3 = glm::vec3(0);
    operation_surface = curve_type = 0;
    no_of_instances = 0;
    num_vertical = 0;
    eps = 0.f;
}


Tema1::~Tema1()
{
}


void Tema1::Init()
{
    auto camera = GetSceneCamera();
    camera->SetPosition(glm::vec3(0, 2.5f, 5)); 
    camera->SetRotation(glm::quat(glm::vec3(-20 * TO_RADIANS, 0, 0)));


    GetCameraInput()->SetActive(true);

    /*ToggleGroundPlane();*/
    
    {
        Shader* shader = new Shader("SurfaceGeneration");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1", "shaders", "GeometryShader.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
        textures["legTex"] = new Texture2D();
        textures["legTex"]->Load2D("assets/textures/textura_masa.jpg", GL_CLAMP_TO_EDGE);
        glBindTexture(GL_TEXTURE_2D, textures["legTex"]->GetTextureID());
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);


    }
    {
        Shader* shader = new Shader("TableTop");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1", "shaders", "VertexShader_Blat.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1", "shaders", "GeometryShader_Blat.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();

        if (!shader->program) {
            cout << "ERROR: TableTop SHADER NOT LOADED!\n";
        }

        shaders["TableTop"] = shader;
    }


    // Parametrii instancing
    no_of_instances = 12;    
    num_vertical = 12;
    eps = 0.001f;

    vector<VertexFormat> vertices{ VertexFormat(glm::vec3(0.0f)) };
    vector<unsigned int> indices{ 0 };

	Mesh* leg = new Mesh("leg");
    leg->InitFromData(vertices, indices);
    leg->SetDrawMode(GL_POINTS);

	meshes["leg"] = leg;

    vector<float> u_values(no_of_instances);
    for (int i = 0; i < no_of_instances; i++)
        u_values[i] = float(i) / float(no_of_instances - 1);
    GLuint uBuffer;

    glGenBuffers(1, &uBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, uBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * u_values.size(), u_values.data(), GL_STATIC_DRAW);

    GLuint vao = leg->GetBuffers()->m_VAO;
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, leg->GetBuffers()->m_VBO[0]);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)0);

    glBindBuffer(GL_ARRAY_BUFFER, uBuffer);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(float), (void*)0);
    glVertexAttribDivisor(1, 1);

	tableLength = 4.0f;
    tableWidth = 2.0f;
	tableHeight = 0.5f;

	Mesh* tableTop = new Mesh("tabletop");
    tableTop->InitFromData(vertices, indices);
	tableTop->SetDrawMode(GL_POINTS);
	meshes["tabletop"] = tableTop;

    // cutia televizorului
    Mesh* tvBox = new Mesh("tvBox");

    vector<VertexFormat> verts;
    vector<unsigned int> idx;

    float w = 1.0f;
    float h = 0.6f;
    float d = 1.0f;

    float x = w * 0.5f;
    float y = h * 0.5f;
    float z = d * 0.5f;

    verts = {

        VertexFormat(glm::vec3(-x, -y, +z)),
        VertexFormat(glm::vec3(+x, -y, +z)),
        VertexFormat(glm::vec3(+x, +y, +z)),
        VertexFormat(glm::vec3(-x, +y, +z)),

        VertexFormat(glm::vec3(-x, -y, -z)),
        VertexFormat(glm::vec3(+x, -y, -z)),
        VertexFormat(glm::vec3(+x, +y, -z)),
        VertexFormat(glm::vec3(-x, +y, -z))
    };

    idx = {
        // fata
        0, 1, 2,   0, 2, 3,
        // spate
        5, 4, 7,   5, 7, 6,
        // stanga
        4, 0, 3,   4, 3, 7,
        // dreapta
        1, 5, 6,   1, 6, 2,
        // jos
        4, 5, 1,   4, 1, 0,
        // sus
        3, 2, 6,   3, 6, 7
    };

    tvBox->InitFromData(verts, idx);
    meshes["tvBox"] = tvBox;

    {
        Shader* shader = new Shader("Simple");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1",
            "shaders", "VertexShaderTV.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1",
            "shaders", "FragmentShaderTV.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders["Simple"] = shader;
    }
    textures["tvBoxTex"] = new Texture2D();
    textures["tvBoxTex"]->Load2D("assets/textures/cutie_televizor.jpg", GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D, textures["tvBoxTex"]->GetTextureID());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);


    // ecran tv
    Mesh* tvScreen = new Mesh("tvScreen");
    vector<VertexFormat> v{ VertexFormat(glm::vec3(0)) };
    vector<unsigned int> idx_ecran{ 0 };

    tvScreen->InitFromData(v, idx_ecran);
    tvScreen->SetDrawMode(GL_POINTS);
    meshes["tvScreen"] = tvScreen;

    {
        Shader* shader = new Shader("ScreenShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1",
            "shaders", "VertexShader_Ecran.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1",
            "shaders", "GeometryShader_Ecran.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1",
            "shaders", "FragmentShader_Ecran.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders["ScreenShader"] = shader;
    }

    // vaza
    Mesh* vase = new Mesh("vase");
    vector<VertexFormat> vv{ VertexFormat(glm::vec3(0)) };
    vector<unsigned int> ii{ 0 };

    vase->InitFromData(vv, ii);
    vase->SetDrawMode(GL_POINTS);
    meshes["vase"] = vase;

    {
        Shader* shader = new Shader("VaseShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1/shaders/VertexShader_Vaza.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1/shaders/GeometryShader_Vaza.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1/shaders/FragmentShader_Vaza.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders["VaseShader"] = shader;
        textures["vaseTex"] = new Texture2D();
        textures["vaseTex"]->Load2D("assets/textures/vaza.jpg", GL_CLAMP_TO_EDGE);

        glBindTexture(GL_TEXTURE_2D, textures["vaseTex"]->GetTextureID());

        glGenerateMipmap(GL_TEXTURE_2D);


        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);


    }

    // MESH pentru lampa – baza
    {
        Mesh* lampBase = new Mesh("lampBase");
        vector<VertexFormat> v{ VertexFormat(glm::vec3(0)) };
        vector<unsigned int> i{ 0 };

        lampBase->InitFromData(v, i);
        lampBase->SetDrawMode(GL_POINTS);

        meshes["lampBase"] = lampBase;
    }

    // MESH pentru abajur
    {
        Mesh* lampshade = new Mesh("lampshade");
        vector<VertexFormat> v{ VertexFormat(glm::vec3(0)) };
        vector<unsigned int> i{ 0 };

        lampshade->InitFromData(v, i);
        lampshade->SetDrawMode(GL_POINTS);

        meshes["lampshade"] = lampshade;
    }
    {
        Shader* shader = new Shader("LampBaseShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir,
            SOURCE_PATH::M2, "tema1/shaders/VertexShader_Simple.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir,
            SOURCE_PATH::M2, "tema1/shaders/GeometryShader_LampaBaza.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir,
            SOURCE_PATH::M2, "tema1/shaders/FragmentShader_Simple.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders["LampBaseShader"] = shader;
    }
    {
        Shader* shader = new Shader("LampshadeShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir,
            SOURCE_PATH::M2, "tema1/shaders/VertexShader_Simple.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir,
            SOURCE_PATH::M2, "tema1/shaders/GeometryShader_LampaAbajur.glsl"), GL_GEOMETRY_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir,
            SOURCE_PATH::M2, "tema1/shaders/FragmentShader_Simple.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders["LampshadeShader"] = shader;
    }
 
    textures["lampBaseTex"] = new Texture2D();
    textures["lampBaseTex"]->Load2D("assets/textures/lampa_picior.jpg", GL_REPEAT);

    glBindTexture(GL_TEXTURE_2D, textures["lampBaseTex"]->GetTextureID());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glGenerateMipmap(GL_TEXTURE_2D);

    textures["lampShadeTex"] = new Texture2D();
    textures["lampShadeTex"]->Load2D("assets/textures/abajur.jpg", GL_REPEAT);

    glBindTexture(GL_TEXTURE_2D, textures["lampShadeTex"]->GetTextureID());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glGenerateMipmap(GL_TEXTURE_2D);


    textures["roomTex"] = new Texture2D();
    textures["roomTex"]->Load2D("assets/textures/wall.jpg", GL_REPEAT);

    glBindTexture(GL_TEXTURE_2D, textures["roomTex"]->GetTextureID());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    Mesh* room = new Mesh("room");

    vector<VertexFormat> rverts;
    vector<unsigned int> ridx;

    float W = 20.0f;
    float H = 20.0f;
    float D = 20.0f;

    float x1 = W * 0.5f;
    float y1 = H * 0.5f;
    float z1 = D * 0.5f;

    rverts = {
        VertexFormat(glm::vec3(-x1, -y1, +z1)),
        VertexFormat(glm::vec3(+x1, -y1, +z1)),
        VertexFormat(glm::vec3(+x1, +y1, +z1)),
        VertexFormat(glm::vec3(-x1, +y1, +z1)),

        VertexFormat(glm::vec3(-x1, -y1, -z1)),
        VertexFormat(glm::vec3(+x1, -y1, -z1)),
        VertexFormat(glm::vec3(+x1, +y1, -z1)),
        VertexFormat(glm::vec3(-x1, +y1, -z1))
    };

    // INDICI INVERSAȚI (DESENAȚI DIN INTERIOR)
    ridx = {
        0, 2, 1,   0, 3, 2,   // fata
        5, 7, 4,   5, 6, 7,   // spate
        4, 3, 0,   4, 7, 3,   // stanga
        1, 6, 5,   1, 2, 6,   // dreapta
        4, 1, 5,   4, 0, 1,   // jos
        3, 6, 2,   3, 7, 6    // sus
    };

    room->InitFromData(rverts, ridx);
    meshes["room"] = room;
    {
        Mesh* sphere = new Mesh("sphere");
        sphere->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
        meshes["sphere"] = sphere;
    }
    
    TextureManager::LoadTexture(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::TEXTURES), "particle2.png");

    fireworkGeneratorPos = glm::vec3(0.0f, 1.2f, 0.0f);
    fireworkTimer = 0.0f;

    {
        Shader* shader = new Shader("Fireworks");

        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1/shaders/Particle_fireworks.VS.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1/shaders/Particle_simple.FS.glsl"), GL_FRAGMENT_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M2, "tema1/shaders/Particle.GS.glsl"), GL_GEOMETRY_SHADER);

        shader->CreateAndLink();
        shaders["Fireworks"] = shader;

        shader->Use();
        glUniform3fv(glGetUniformLocation(shader->program, "generator_position"),
            1, glm::value_ptr(fireworkGeneratorPos));
    }

    ResetParticlesFireworks();



}


void Tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema1::RenderMeshInstanced(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, int instances, const glm::vec3& color)
{
    if (!mesh || !shader || !shader->GetProgramID())
        return;

    // Render an object using the specified shader
    glUseProgram(shader->program);

    // Bind model matrix
    GLint loc_model_matrix = glGetUniformLocation(shader->program, "Model");
    glUniformMatrix4fv(loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // Bind view matrix
    glm::mat4 viewMatrix = GetSceneCamera()->GetViewMatrix();
    int loc_view_matrix = glGetUniformLocation(shader->program, "View");
    glUniformMatrix4fv(loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Bind projection matrix
    glm::mat4 projectionMatrix = GetSceneCamera()->GetProjectionMatrix();
    int loc_projection_matrix = glGetUniformLocation(shader->program, "Projection");
    glUniformMatrix4fv(loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    // Draw the object instanced
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    //glDrawElementsInstanced(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, (void*)0, instances);
    glDrawArraysInstanced(GL_POINTS, 0, 1, instances);

	

}


void Tema1::Update(float deltaTimeSeconds)
{
    ClearScreen(glm::vec3(0.121, 0.168, 0.372));
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    Shader* shader = shaders["SurfaceGeneration"];
    shader->Use();
    glActiveTexture(GL_TEXTURE0);
    textures["legTex"]->Bind();
    glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);

    glUniform1i(glGetUniformLocation(shader->program, "no_of_instances"), no_of_instances);
    glUniform1i(glGetUniformLocation(shader->program, "num_vertical"), num_vertical);
    glUniform1f(glGetUniformLocation(shader->program, "eps"), eps);

    // Pozițiile celor 4 picioare
    glm::vec3 legPositions[4] = {
    { +0.5f, 0.0f, +0.4f }, 
    { -0.5f, 0.0f, +0.4f }, 
    { +0.5f, 0.0f, -0.4f },
    { -0.5f, 0.0f, -0.4f }
    };

    GLint locOffset = glGetUniformLocation(shader->program, "legOffset");


    for (int i = 0; i < 4; i++) {
        glUniform3fv(locOffset, 1, glm::value_ptr(legPositions[i]));
        RenderMeshInstanced(meshes["leg"], shader, glm::mat4(1), no_of_instances);
    }

    // Blat
    Shader* tableShader = shaders["TableTop"];
    tableShader->Use();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textures["legTex"]->GetTextureID());
    glUniform1i(glGetUniformLocation(tableShader->program, "texture_1"), 0);

    GLint locSize = glGetUniformLocation(tableShader->program, "size");
    glUniform3f(locSize, tableLength, tableHeight, tableWidth);

    GLint locSamples = glGetUniformLocation(tableShader->program, "curveSamples");
    glUniform1i(locSamples, 12);

    glm::mat4 tabletopModel = glm::translate(glm::mat4(1), glm::vec3(0, 0.85f, 0));


    glUniformMatrix4fv(
        glGetUniformLocation(tableShader->program, "Model"),
        1, GL_FALSE, glm::value_ptr(tabletopModel)
    );

    glUniformMatrix4fv(
        glGetUniformLocation(tableShader->program, "View"),
        1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix())
    );

    glUniformMatrix4fv(
        glGetUniformLocation(tableShader->program, "Projection"),
        1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix())
    );

    glBindVertexArray(meshes["tabletop"]->GetBuffers()->m_VAO);
    glDrawElements(
        meshes["tabletop"]->GetDrawMode(),
        static_cast<int>(meshes["tabletop"]->indices.size()),
        GL_UNSIGNED_INT, 0
    );

    {
        Shader* shader = shaders["Simple"];


        shader->Use();

        glm::mat4 modelTV = glm::mat4(1);

        float tableTopHeight = 1.2f;
        float tvHalfHeight = 0.6f * 0.5f;
        modelTV = glm::translate(modelTV, glm::vec3(0.0f, tableTopHeight + tvHalfHeight + 0.25f, 0.0f));
        modelTV = glm::scale(modelTV, glm::vec3(1.5f, 1.5f, 1.5f));


     
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures["tvBoxTex"]->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);
       

        glUniformMatrix4fv(
            glGetUniformLocation(shader->program, "Model"),
            1, GL_FALSE, glm::value_ptr(modelTV)
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shader->program, "View"),
            1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix())
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shader->program, "Projection"),
            1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix())
        );

        glBindVertexArray(meshes["tvBox"]->GetBuffers()->m_VAO);
        glDrawElements(
            meshes["tvBox"]->GetDrawMode(),
            (int)meshes["tvBox"]->indices.size(),
            GL_UNSIGNED_INT,
            0
        );
    }

    //ecran televizor
    {
        
        Shader* scr = shaders["ScreenShader"];
        scr->Use();

        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, glm::vec3(0, 1.45f, 0));
        model = glm::translate(model, glm::vec3(0, 0, 0.78f));
        

        glUniformMatrix4fv(glGetUniformLocation(scr->program, "Model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(scr->program, "View"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(scr->program, "Projection"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));

        glUniform1f(glGetUniformLocation(scr->program, "height"), 0.22f);
        glUniform1i(glGetUniformLocation(scr->program, "samplesProfile"), 8);
        glUniform1i(glGetUniformLocation(scr->program, "samplesRotate"), 8);
        glUniform1f(glGetUniformLocation(scr->program, "scaleWidth"), 3.0f);

        RenderMesh(meshes["tvScreen"], scr, model);

    }
    {
        Shader* vaseSh = shaders["VaseShader"];
        vaseSh->Use();
   

        glm::vec3 lightPos = glm::vec3(1.35f, 2.5f, 3.4f);
        glUniform3f(glGetUniformLocation(vaseSh->program, "light_position"),
            lightPos.x, lightPos.y, lightPos.z);


        glm::vec3 lightDir = glm::normalize(glm::vec3(0, -0.3f, -1.0f));
        glUniform3f(glGetUniformLocation(vaseSh->program, "light_direction"),
            lightDir.x, lightDir.y, lightDir.z);

        
        glm::mat4 invView = glm::inverse(GetSceneCamera()->GetViewMatrix());
        glm::vec3 eye = glm::vec3(invView[3]);

        glUniform3f(glGetUniformLocation(vaseSh->program, "eye_position"),
            eye.x, eye.y, eye.z);


        float time = Engine::GetElapsedTime();
        float flicker = 0.85f + 0.15f * sin(time * 2.0f);

        glUniform1f(glGetUniformLocation(vaseSh->program, "light_flicker"), flicker);


        glUniform1f(glGetUniformLocation(vaseSh->program, "spot_inner"),
            glm::cos(glm::radians(14.0f)));

        glUniform1f(glGetUniformLocation(vaseSh->program, "spot_outer"),
            glm::cos(glm::radians(22.0f)));


        glm::mat4 modelV1 = glm::translate(glm::mat4(1), glm::vec3(-1.5f, 1.4f, 0.0f));
        modelV1 = glm::scale(modelV1, glm::vec3(0.5f, 0.5f, 0.5f));
        glm::mat4 modelV2 = glm::translate(glm::mat4(1), glm::vec3(+1.5f, 1.4f, 0.0f));
        modelV2 = glm::scale(modelV2, glm::vec3(0.5f, 0.5f, 0.5f));

        glUniformMatrix4fv(glGetUniformLocation(vaseSh->program, "Model"), 1, GL_FALSE, glm::value_ptr(modelV1));
        glUniformMatrix4fv(glGetUniformLocation(vaseSh->program, "View"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(vaseSh->program, "Projection"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));

        glUniform1i(glGetUniformLocation(vaseSh->program, "samplesProfile"), 8);
        glUniform1i(glGetUniformLocation(vaseSh->program, "samplesRotate"), 8);

       
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures["vaseTex"]->GetTextureID());
        glUniform1i(glGetUniformLocation(vaseSh->program, "texture_1"), 0);

      
        glUniformMatrix4fv(glGetUniformLocation(vaseSh->program, "Model"), 1, GL_FALSE,
            glm::value_ptr(modelV1));

        glBindVertexArray(meshes["vase"]->GetBuffers()->m_VAO);
        glDrawElements(
            meshes["vase"]->GetDrawMode(),
            static_cast<int>(meshes["vase"]->indices.size()),
            GL_UNSIGNED_INT, 0
        );

       
        glUniformMatrix4fv(glGetUniformLocation(vaseSh->program, "Model"), 1, GL_FALSE,
            glm::value_ptr(modelV2));

        glBindVertexArray(meshes["vase"]->GetBuffers()->m_VAO);
        glDrawElements(
            meshes["vase"]->GetDrawMode(),
            static_cast<int>(meshes["vase"]->indices.size()),
            GL_UNSIGNED_INT, 0
        );
    }
   
    {
        
        float tableOffsetZ = 3.5f;

        
        Shader* shader2 = shaders["SurfaceGeneration"];
        shader2->Use();
        glActiveTexture(GL_TEXTURE0);
        textures["legTex"]->Bind();
        glUniform1i(glGetUniformLocation(shader2->program, "texture_1"), 0);
        

        glUniform1i(glGetUniformLocation(shader2->program, "no_of_instances"), no_of_instances);
        glUniform1i(glGetUniformLocation(shader2->program, "num_vertical"), num_vertical);
        glUniform1f(glGetUniformLocation(shader2->program, "eps"), eps);

        glm::vec3 legPositions2[4] = {
            { +0.5f, 0.0f, +0.4f + tableOffsetZ }, 
            { -0.5f, 0.0f, +0.4f + tableOffsetZ },
            { +0.5f, 0.0f, -0.4f + tableOffsetZ },
            { -0.5f, 0.0f, -0.4f + tableOffsetZ } 
        };

        GLint locOffset2 = glGetUniformLocation(shader2->program, "legOffset");

        for (int i = 0; i < 4; i++) {
            glUniform3fv(locOffset2, 1, glm::value_ptr(legPositions2[i]));
            RenderMeshInstanced(meshes["leg"], shader2, glm::mat4(1), no_of_instances);
        }

        Shader* top2 = shaders["TableTop"];
        top2->Use();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures["legTex"]->GetTextureID());
        glUniform1i(glGetUniformLocation(top2->program, "texture_1"), 0);

        glUniform3f(
            glGetUniformLocation(top2->program, "size"),
            tableLength, tableHeight, tableWidth
        );

        glUniform1i(
            glGetUniformLocation(top2->program, "curveSamples"),
            12
        );

        glm::mat4 tabletopModel2 =
            glm::translate(glm::mat4(1), glm::vec3(0, 0.85f, tableOffsetZ));

        glUniformMatrix4fv(
            glGetUniformLocation(top2->program, "Model"),
            1, GL_FALSE, glm::value_ptr(tabletopModel2)
        );

        glUniformMatrix4fv(
            glGetUniformLocation(top2->program, "View"),
            1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix())
        );

        glUniformMatrix4fv(
            glGetUniformLocation(top2->program, "Projection"),
            1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix())
        );

        glBindVertexArray(meshes["tabletop"]->GetBuffers()->m_VAO);
        glDrawElements(
            meshes["tabletop"]->GetDrawMode(),
            static_cast<int>(meshes["tabletop"]->indices.size()),
            GL_UNSIGNED_INT, 0
        );
        
        
    }
    
    {
        Shader* sh = shaders["LampBaseShader"];
        sh->Use();

        glm::mat4 model = glm::mat4(1);
        float tableOffsetZ = 3.5f;

        
        model = glm::translate(model, glm::vec3(1.25f, 1.1f, tableOffsetZ));

        
        model = glm::scale(model, glm::vec3(1.5f));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures["lampBaseTex"]->GetTextureID());
        glUniform1i(glGetUniformLocation(sh->program, "texture_1"), 0);

        glUniformMatrix4fv(glGetUniformLocation(sh->program, "Model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(sh->program, "View"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(sh->program, "Projection"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));

        glUniform1i(glGetUniformLocation(sh->program, "samplesProfile"), 10);
        glUniform1i(glGetUniformLocation(sh->program, "samplesRotate"), 10);

        glBindVertexArray(meshes["lampBase"]->GetBuffers()->m_VAO);
        glDrawArrays(GL_POINTS, 0, 1);
    }

    {
        Shader* sh = shaders["LampshadeShader"];
        sh->Use();

        glm::mat4 model = glm::mat4(1);
        float tableOffsetZ = 3.5f;

        model = glm::translate(model, glm::vec3(1.27f, 2.4f, tableOffsetZ));

        model = glm::scale(model, glm::vec3(0.45f));
        model = glm::rotate(model, RADIANS(180.0f), glm::vec3(0, 1, 0));

        model = glm::rotate(model, RADIANS(90.0f), glm::vec3(1, 0, 0));
       

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures["lampShadeTex"]->GetTextureID());
        glUniform1i(glGetUniformLocation(sh->program, "texture_1"), 0);

        glUniformMatrix4fv(glGetUniformLocation(sh->program, "Model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(sh->program, "View"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(sh->program, "Projection"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));

        glUniform1i(glGetUniformLocation(sh->program, "samplesProfile"), 10);
        glUniform1i(glGetUniformLocation(sh->program, "samplesRotate"), 10);

        glBindVertexArray(meshes["lampshade"]->GetBuffers()->m_VAO);
        glDrawArrays(GL_POINTS, 0, 1);
    }
    
    {
        Shader* shader = shaders["Simple"];
        shader->Use();

        glm::mat4 model = glm::mat4(1);

        float H = 20.0f;
        model = glm::translate(model, glm::vec3(0.0f, H * 0.5f, 0.0f));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures["roomTex"]->GetTextureID());
        glUniform1i(glGetUniformLocation(shader->program, "texture_1"), 0);

        glUniformMatrix4fv(glGetUniformLocation(shader->program, "Model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shader->program, "View"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(shader->program, "Projection"), 1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix()));

        glBindVertexArray(meshes["room"]->GetBuffers()->m_VAO);
        glDrawElements(
            meshes["room"]->GetDrawMode(),
            (int)meshes["room"]->indices.size(),
            GL_UNSIGNED_INT,
            0
        );
    }
    
    {
        Shader* shader = shaders["Simple"];
        shader->Use();

        float tableOffsetZ = 3.5f;
        glm::vec3 lampLightPos = glm::vec3(1.3f, 2.4f, tableOffsetZ - 0.1f);

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, lampLightPos);
        model = glm::scale(model, glm::vec3(0.1f));

        glUniformMatrix4fv(
            glGetUniformLocation(shader->program, "Model"),
            1, GL_FALSE, glm::value_ptr(model)
        );
        glUniformMatrix4fv(
            glGetUniformLocation(shader->program, "View"),
            1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetViewMatrix())
        );
        glUniformMatrix4fv(
            glGetUniformLocation(shader->program, "Projection"),
            1, GL_FALSE, glm::value_ptr(GetSceneCamera()->GetProjectionMatrix())
        );

        RenderMesh(meshes["sphere"], shader, model);
    }


    {
        Shader* shader = shaders["Fireworks"];
        shader->Use();

        

        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);
        glDisable(GL_DEPTH_TEST);

        TextureManager::GetTexture("particle2.png")->BindToTextureUnit(GL_TEXTURE0);

        glUniform3fv(glGetUniformLocation(shader->program, "generator_position"),
            1, glm::value_ptr(fireworkGeneratorPos));

        glUniform1f(glGetUniformLocation(shader->program, "deltaTime"),
            deltaTimeSeconds);

        glUniform1f(glGetUniformLocation(shader->program, "offset"), 0.05f);

        glUniform3fv(glGetUniformLocation(shader->program, "fireworkColor"),
            1, glm::value_ptr(fireworkColor));

        fireworkTimer += deltaTimeSeconds;

        if (fireworkTimer > 4.0f)
        {
            ResetParticlesFireworks();
            fireworkTimer = 0.0f;
        }

        particleEffect->Render(GetSceneCamera(), shader);

        glEnable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);
    }







}


void Tema1::FrameEnd()
{
#if 0 // 0
    DrawCoordinateSystem();
#endif
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Tema1::OnInputUpdate(float deltaTime, int mods)
{
    // Treat continuous update based on input

    // You can move the control points around by using the dedicated key,
    // in combination with Ctrl, Shift, or both.
    float speed = 3 * deltaTime;

    if (window->KeyHold(GLFW_KEY_W)) GetSceneCamera()->MoveForward(speed);
    if (window->KeyHold(GLFW_KEY_S)) GetSceneCamera()->MoveBackward(speed);
    if (window->KeyHold(GLFW_KEY_A)) GetSceneCamera()->MoveLeft(speed);
    if (window->KeyHold(GLFW_KEY_D)) GetSceneCamera()->MoveRight(speed);


    
    float delta = deltaTime;
    auto keyMaps = std::vector<std::pair<glm::vec3&, uint32_t>>
    {
        { control_p0, GLFW_KEY_1 },
        { control_p1, GLFW_KEY_2 },
        { control_p2, GLFW_KEY_3 },
        { control_p3, GLFW_KEY_4 }
    };

    for (const auto& k : keyMaps)
    {
        if (window->KeyHold(k.second))
        {
            if (mods & GLFW_MOD_SHIFT && mods & GLFW_MOD_CONTROL)
            {
                k.first.y -= delta;
            }
            else if (mods & GLFW_MOD_CONTROL)
            {
                k.first.y += delta;
            }
            else if (mods & GLFW_MOD_SHIFT)
            {
                k.first.x -= delta;
            }
            else
            {
                k.first.x += delta;
            }

            std::cout << glm::vec2(control_p0) << glm::vec2(control_p1) << glm::vec2(control_p2) << glm::vec2(control_p3) << "\n";
        }
    }
}


void Tema1::OnKeyPress(int key, int mods)
{
    // TODO(student): Use keys to change the number of instances and the
    // number of generated points. Avoid the camera keys, and avoid the
    // the keys from `OnInputUpdate`.

}


void Tema1::OnKeyRelease(int key, int mods)
{
    // Add key release event
    if (key == GLFW_KEY_EQUAL)
    {
        no_of_instances++;
    }
    if (key == GLFW_KEY_MINUS)
    {
        no_of_instances--;
        if (no_of_instances < 1)
        {
            no_of_instances = 1;
        }
    }
    if (key == GLFW_KEY_RIGHT_BRACKET)
    {
        no_of_generated_points++;
    }
    if (key == GLFW_KEY_LEFT_BRACKET)
    {
        no_of_generated_points--;
        if (no_of_generated_points < 2)
        {
            no_of_generated_points = 2;
        }
    }
    // Translation
    if (key == GLFW_KEY_T)
    {
        operation_surface = 1;
    }
    // Rotation
    if (key == GLFW_KEY_R)
    {
        operation_surface = 0;
    }
    // Bezier
    if (key == GLFW_KEY_B)
    {
        curve_type = 0;
    }
    // Hermite
    if (key == GLFW_KEY_H)
    {
        curve_type = 1;
    }
}


void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
    if (!window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
        return;

    float sens = 0.002f;

    GetSceneCamera()->RotateOY(-deltaX * sens);
    GetSceneCamera()->RotateOX(-deltaY * sens);

    GetSceneCamera()->Update();
  



}


void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
    // Treat mouse scroll event
}


void Tema1::OnWindowResize(int width, int height)
{
    // Treat window resize event
}

void Tema1::ResetParticlesFireworks()
{
    unsigned int nrParticles = 5000;

    particleEffect = new ParticleEffect<Particle>();
    particleEffect->Generate(nrParticles, true);

    auto particleSSBO = particleEffect->GetParticleBuffer();
    Particle* data = const_cast<Particle*>(particleSSBO->GetBuffer());

    glm::vec4 pos(0, 0, 0, 1);
    glm::vec4 speed(0, 6.0f, 0, 0);

    float lifetime = 3.5f;

    for (unsigned int i = 0; i < nrParticles; i++)
    {
        data[i].position = pos;
        data[i].initialPos = pos;

        data[i].speed = speed;
        data[i].initialSpeed = speed;

        data[i].delay = 0.0f;
        data[i].initialDelay = 0.0f;

        
        data[i].lifetime = 0.0001f;
        data[i].initialLifetime = lifetime;
    }

    particleSSBO->SetBufferData(data);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

    fireworkColor = glm::vec3(
        rand() % 100 / 100.0f,
        rand() % 100 / 100.0f,
        rand() % 100 / 100.0f
    );

    fireworkGeneratorPos = glm::vec3(0.0f, 1.2f, 0.0f);
}



