#pragma once

#include <SDL2/SDL_events.h>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

// Free-fly camera.
// WASD moves, Q/E moves down/up, Shift speeds up.
// Hold the right mouse button to look around.
class Camera {
public:
    glm::vec3 position{0.f, 0.f, 5.f};
    float yaw{0.f};     // radians, rotation around the up axis (positive = turn right)
    float pitch{0.f};   // radians, rotation around the right axis (positive = look up)

    float fovY{70.f};   // degrees
    float nearPlane{0.1f};
    float farPlane{10000.f};

    float moveSpeed{3.f};           // units per second
    float fastMultiplier{4.f};      // applied while Shift is held
    float mouseSensitivity{0.002f}; // radians per pixel

    void ProcessEvent(const SDL_Event& event);
    // keyboardEnabled = false skips movement (e.g. while typing into a UI text field)
    void Update(float dt, bool keyboardEnabled = true);

    glm::mat4 GetRotationMatrix() const;
    glm::mat4 GetViewMatrix() const;
    // reverse-Z projection (near -> 1, far -> 0) with Y flipped for Vulkan
    glm::mat4 GetProjectionMatrix(float aspect) const;

    bool IsLooking() const { return m_Looking; }

private:
    bool m_Looking{false};
};
