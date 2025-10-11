//
// Created by tamara on 6/28/25.
//
#include <engine/graphics/GraphicsController.hpp>
#include <engine/platform/PlatformController.hpp>

#include <GuiController.hpp>
#include <MainController.hpp>
#include <imgui.h>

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

        if (ImGui::Button("Focus Camera on model")) {
            auto main = engine::core::Controller::get<app::MainController>();
            main->focusCameraOnModel();

        }

        ImGui::End();

        graphics->end_gui();
    }

}
