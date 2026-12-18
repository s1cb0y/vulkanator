#include <demo_app.h>
#include <vknator_engine.h>

#include "imgui.h"
#include <glm/gtx/transform.hpp>

void DemoApp::OnInit(VknatorEngine& engine){
    m_Engine = &engine;
    m_Nodes = engine.LoadMeshes("../assets/basicmesh.glb");
    engine.SetActiveCamera(&m_Camera);
}

void DemoApp::OnEvent(const SDL_Event& event){
    m_Camera.ProcessEvent(event);
}

void DemoApp::OnUpdate(float dt){
    // only block movement while typing into an ImGui text field
    m_Camera.Update(dt, !ImGui::GetIO().WantTextInput);
}

void DemoApp::OnRender(DrawContext& ctx){
    // all meshes in basicmesh.glb sit at the origin (Cube and Sphere would enclose Suzanne),
    // so only draw Suzanne there and place the cubes separately below
    if (auto it = m_Nodes.find("Suzanne"); it != m_Nodes.end()){
        it->second->Draw(glm::mat4{1.f}, ctx);
    }

    if (auto it = m_Nodes.find("Cube"); it != m_Nodes.end()){
        for (int x = -3; x < 3; x++){
            glm::mat4 scale = glm::scale(glm::vec3{0.2f});
            glm::mat4 translation = glm::translate(glm::vec3{x, 1, 0});
            it->second->Draw(translation * scale, ctx);
        }
    }
}

void DemoApp::OnImGui(){
    if (ImGui::Begin("Camera")){
        ImGui::TextUnformatted("WASD: move | Q/E: down/up | Shift: fast | hold RMB: look");
        ImGui::DragFloat3("Position", &m_Camera.position.x, 0.05f);

        float yawDeg = glm::degrees(m_Camera.yaw);
        float pitchDeg = glm::degrees(m_Camera.pitch);
        if (ImGui::DragFloat("Yaw", &yawDeg, 0.5f)) m_Camera.yaw = glm::radians(yawDeg);
        if (ImGui::SliderFloat("Pitch", &pitchDeg, -89.f, 89.f)) m_Camera.pitch = glm::radians(pitchDeg);

        ImGui::SliderFloat("FOV", &m_Camera.fovY, 20.f, 120.f);
        ImGui::SliderFloat("Speed", &m_Camera.moveSpeed, 0.1f, 50.f, "%.1f", ImGuiSliderFlags_Logarithmic);

        if (ImGui::Button("Reset")){
            m_Camera = Camera{};
        }
    }
    ImGui::End();
}

void DemoApp::OnShutdown(){
    m_Engine->SetActiveCamera(nullptr);
    m_Nodes.clear();
}
