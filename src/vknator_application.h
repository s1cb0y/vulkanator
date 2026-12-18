#pragma once

#include <SDL2/SDL_events.h>

class VknatorEngine;
struct DrawContext;

// Base class for everything that is specific to a demo / game / tool.
// The engine owns the window, the Vulkan objects and the frame loop and calls
// these hooks; the application owns the scene content, camera and UI.
class Application {
public:
    virtual ~Application() = default;

    // called once after the engine is fully initialized (load assets, set camera, ...)
    virtual void OnInit(VknatorEngine& engine) {}
    // SDL events not captured by ImGui
    virtual void OnEvent(const SDL_Event& event) {}
    // per-frame logic, dt in seconds
    virtual void OnUpdate(float dt) {}
    // submit the objects to draw this frame
    virtual void OnRender(DrawContext& ctx) {}
    // build application UI (inside an ImGui frame)
    virtual void OnImGui() {}
    // called after the GPU is idle, before the engine shuts down
    virtual void OnShutdown() {}
};
