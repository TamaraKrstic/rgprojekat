//
// Created by tamara on 6/28/25.
//
#include <engine/graphics/GraphicsController.hpp>
#include <engine/platform/PlatformController.hpp>

#include <GuiController.hpp>
#include <MainController.hpp>
#include <imgui.h>
#include <glm/gtc/type_ptr.hpp>

namespace app {
    void GUIController::initialize() {
        set_enable(false);

    }

    void GUIController::poll_events() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        if (platform->key(engine::platform::KeyId::KEY_M).state() == engine::platform::Key::State::JustPressed) {
            set_enable(!is_enabled());
        }
    }

    void GUIController::draw() {
        auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
        auto camera   = graphics->camera();
        graphics->begin_gui();

        ImGui::Begin("Camera info");
        ImGui::Text(" Camera Position:(%f %f %f)", camera->Position.x, camera->Position.y, camera->Position.z);
        auto main = engine::core::Controller::get<MainController>();
        if (ImGui::CollapsingHeader("Directional Light")) {
            ImGui::Checkbox("Enable Directional Light", &main->get_directional_light_enabled());
            ImGui::ColorEdit3("Ambient", glm::value_ptr(main->get_ambient_light()));
            ImGui::ColorEdit3("Diffuse", glm::value_ptr(main->get_directional_light_diffuse()));
            ImGui::ColorEdit3("Specular", glm::value_ptr(main->get_directional_light_specular()));
            ImGui::SliderFloat3("Direction", glm::value_ptr(main->get_dirdirection()), -1.0f, 1.0f);
        }

        ImGui::End();

        graphics->end_gui();
    }

}
