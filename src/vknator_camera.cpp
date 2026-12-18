#include <vknator_camera.h>

#include <SDL2/SDL.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/geometric.hpp>
#include <algorithm>

void Camera::ProcessEvent(const SDL_Event& event){
    switch (event.type){
    case SDL_MOUSEBUTTONDOWN:
        if (event.button.button == SDL_BUTTON_RIGHT){
            m_Looking = true;
            SDL_SetRelativeMouseMode(SDL_TRUE);
        }
        break;
    case SDL_MOUSEBUTTONUP:
        if (event.button.button == SDL_BUTTON_RIGHT){
            m_Looking = false;
            SDL_SetRelativeMouseMode(SDL_FALSE);
        }
        break;
    case SDL_MOUSEMOTION:
        if (m_Looking){
            yaw   += event.motion.xrel * mouseSensitivity;
            pitch -= event.motion.yrel * mouseSensitivity;
            const float limit = glm::radians(89.f);
            pitch = std::clamp(pitch, -limit, limit);
        }
        break;
    default:
        break;
    }
}

void Camera::Update(float dt, bool keyboardEnabled){
    if (!keyboardEnabled){
        return;
    }

    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    // direction in camera space (camera looks down -Z)
    glm::vec3 dir{0.f};
    if (keys[SDL_SCANCODE_W]) dir.z -= 1.f;
    if (keys[SDL_SCANCODE_S]) dir.z += 1.f;
    if (keys[SDL_SCANCODE_A]) dir.x -= 1.f;
    if (keys[SDL_SCANCODE_D]) dir.x += 1.f;
    if (keys[SDL_SCANCODE_E]) dir.y += 1.f;
    if (keys[SDL_SCANCODE_Q]) dir.y -= 1.f;

    if (glm::dot(dir, dir) == 0.f){
        return;
    }

    float speed = moveSpeed;
    if (keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT]){
        speed *= fastMultiplier;
    }

    glm::vec3 worldDir = glm::vec3(GetRotationMatrix() * glm::vec4(glm::normalize(dir), 0.f));
    position += worldDir * speed * dt;
}

glm::mat4 Camera::GetRotationMatrix() const{
    glm::mat4 yawRot   = glm::rotate(glm::mat4(1.f), yaw,   glm::vec3(0.f, -1.f, 0.f));
    glm::mat4 pitchRot = glm::rotate(glm::mat4(1.f), pitch, glm::vec3(1.f,  0.f, 0.f));
    return yawRot * pitchRot;
}

glm::mat4 Camera::GetViewMatrix() const{
    glm::mat4 cameraToWorld = glm::translate(glm::mat4(1.f), position) * GetRotationMatrix();
    return glm::inverse(cameraToWorld);
}

glm::mat4 Camera::GetProjectionMatrix(float aspect) const{
    // near/far swapped -> reverse depth, matches VK_COMPARE_OP_GREATER_OR_EQUAL in the pipelines
    glm::mat4 proj = glm::perspective(glm::radians(fovY), aspect, farPlane, nearPlane);
    // invert Y so we match OpenGL / glTF conventions
    proj[1][1] *= -1.f;
    return proj;
}
