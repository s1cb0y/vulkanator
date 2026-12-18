#pragma once

#include <vknator_application.h>
#include <vknator_camera.h>

#include <memory>
#include <string>
#include <unordered_map>

struct MeshNode;

// Test scene: Suzanne plus a row of cubes, with a free-fly camera.
class DemoApp : public Application {
public:
    void OnInit(VknatorEngine& engine) override;
    void OnEvent(const SDL_Event& event) override;
    void OnUpdate(float dt) override;
    void OnRender(DrawContext& ctx) override;
    void OnImGui() override;
    void OnShutdown() override;

private:
    VknatorEngine* m_Engine{nullptr};
    Camera m_Camera;
    std::unordered_map<std::string, std::shared_ptr<MeshNode>> m_Nodes;
};
