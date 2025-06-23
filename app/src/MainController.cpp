//
// Created by tamara on 6/18/25.
//

#include <engine/core/Controller.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/platform/Window.hpp>
#include <engine/resources/ResourcesController.hpp>

#include "../../engine/test/app/include/app/MainController.hpp"
#include "../include/MainController.hpp"

#include <spdlog/spdlog.h>

namespace app {
    void MainController::initialize() {
        spdlog::info("MainController initialised...");

    }

    bool MainController::loop() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        if (platform->key(engine::platform::KeyId::KEY_ESCAPE).is_down()) {
            return false;
        }
        return true;
    }

    void MainController::draw_flower() {
        auto resources                    = engine::core::Controller::get<engine::resources::ResourcesController>();
        engine::resources::Model *model   = resources->model("purple-flower");
        engine::resources::Shader *shader = resources->shader("basic");
        model->draw(shader);
    }

    void MainController::draw() {
        draw_flower();
    }

}


