//
// Created by tamara on 6/18/25.
//

#include <engine/core/Controller.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/graphics/OpenGL.hpp>
#include <engine/platform/PlatformController.hpp>
#include <engine/platform/Window.hpp>
#include <engine/resources/ResourcesController.hpp>
#include<wayland-client-core.h>

#include "../include/MainController.hpp"

#include <GuiController.hpp>
#include <GL/gl.h>
#include <spdlog/spdlog.h>

namespace app {

    class MainPlatformEventObserver : public::engine::platform::PlatformEventObserver {

    public:
        void on_mouse_move(engine::platform::MousePosition position) override;
    };

    void MainPlatformEventObserver::on_mouse_move(engine::platform::MousePosition position) {
        auto gui_controller = engine::core::Controller::get<GUIController>();
        if (!gui_controller->is_enabled()) {
            auto camera = engine::core::Controller::get<engine::graphics::GraphicsController>()->camera();
            float sensitivity_multiplier = 3.0f;
            camera->rotate_camera(position.dx * sensitivity_multiplier, position.dy * sensitivity_multiplier);
        }

    }

    void MainController::initialize() {
        spdlog::info("MainController initialised...");

        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        platform->register_platform_event_observer(std::make_unique<MainPlatformEventObserver>());
        engine::graphics::OpenGL::enable_depth_testing();

        auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
        auto camera   = graphics->camera();

        camera->Position = glm::vec3(0.0f);

        glm::vec3 target    = glm::vec3(18.0f, -5.0f, 5.0f);
        glm::vec3 direction = glm::normalize(target - camera->Position);

        float yaw   = glm::degrees(atan2(direction.z, direction.x));
        float pitch = glm::degrees(asin(direction.y));

        float deltayaw   = yaw - camera->Yaw + 17.0f;
        float deltapitch = pitch - camera->Pitch + 3.0f;

        camera->rotate_camera(deltayaw / camera->MouseSensitivity, deltapitch / camera->MouseSensitivity);

    }

    bool MainController::loop() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        if (platform->key(engine::platform::KeyId::KEY_ESCAPE).is_down()) {
            return false;
        }
        return true;
    }

    void MainController::draw_dancegame() {
        auto resources                      = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto graphics                       = engine::core::Controller::get<engine::graphics::GraphicsController>();
        engine::resources::Model *dancegame = resources->model("dancegame");
        engine::resources::Shader *shader   = resources->shader("basic");

        shader->use();
        shader->set_mat4("projection", graphics->projection_matrix());
        shader->set_mat4("view", graphics->camera()->view_matrix());

        shader->set_int("material.texture_diffuse1", 0);
        shader->set_int("material.texture_specular1", 1);
        shader->set_float("material.shininess", 64.0f);

        glm::mat4 model        = glm::mat4(1.0f);
        glm::vec3 pivot_offset = glm::vec3(-18.0f, -0.14f, 1.65f);
        model                  = glm::translate(model, glm::vec3(18.0f, -5.0f, 5.0f));
        model                  = glm::rotate(model, glm::radians(-88.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        model                  = glm::translate(model, -pivot_offset);
        model                  = glm::scale(model, glm::vec3(model_scale));
        model                  = glm::translate(model, pivot_offset);
        shader->set_vec3("viewPos", graphics->camera()->Position);

        //dirLight
        if (dir_light_enabled) {
            shader->set_vec3("dirLight.direction", dir_light_direction);
            shader->set_vec3("dirLight.ambient", dir_light_ambient);
            shader->set_vec3("dirLight.diffuse", dir_light_diffuse);
            shader->set_vec3("dirLight.specular", dir_light_specular);
        } else {
            shader->set_vec3("dirLight.ambient", glm::vec3(0.0f));
            shader->set_vec3("dirLight.diffuse", glm::vec3(0.0f));
            shader->set_vec3("dirLight.specular", glm::vec3(0.0f));
        }
        //SpotLight
        shader->set_vec3("spotLight.position", graphics->camera()->Position);
        shader->set_vec3("spotLight.direction", graphics->camera()->Front);
        shader->set_float("spotLight.cutOff", glm::cos(glm::radians(spotlight_cutoff_deg)));
        shader->set_float("spotLight.outercutOff", glm::cos(glm::radians(spotlight_outer_deg)));
        shader->set_float("spotLight.constant", 1.0f);
        shader->set_float("spotLight.linear", 0.02f);
        shader->set_float("spotLight.quadratic", 0.001f);
        shader->set_vec3("spotLight.ambient", spotlight_color * 0.02f);
        shader->set_vec3("spotLight.diffuse", spotlight_color);
        shader->set_vec3("spotLight.specular", spotlight_color);

        shader->set_mat4("model", model);

        dancegame->draw(shader);
    }

    void MainController::update_camera() {
        auto gui_controller = engine::core::Controller::get<GUIController>();
        if (gui_controller->is_enabled()) {
            return;
        }
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
        auto camera   = graphics->camera();
        float dt      = platform->dt();
        if (platform->key(engine::platform::KeyId::KEY_W).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::FORWARD, dt);
        }
        if (platform->key(engine::platform::KeyId::KEY_S).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::BACKWARD, dt);
        }
        if (platform->key(engine::platform::KeyId::KEY_A).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::LEFT, dt);
        }
        if (platform->key(engine::platform::KeyId::KEY_D).is_down()) {
            camera->move_camera(engine::graphics::Camera::Movement::RIGHT, dt);
        }

    }

    void MainController::update_lighting() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();

        if (platform->key(engine::platform::KeyId::KEY_UP).is_down()) {
            spotlight_cutoff_deg = std::min(spotlight_cutoff_deg + 0.8f, 89.0f);
            spotlight_outer_deg  = spotlight_cutoff_deg + 5.0f;
        }
        if (platform->key(engine::platform::KeyId::KEY_DOWN).is_down()) {
            spotlight_cutoff_deg = std::max(spotlight_cutoff_deg - 0.5f, 1.0f);
            spotlight_outer_deg  = spotlight_cutoff_deg + 5.0f;
        }

    }

    void MainController::playgame() {
        auto platform       = engine::core::Controller::get<engine::platform::PlatformController>();
        double current_time = platform->frame_time().current;

        if (platform->key(engine::platform::KeyId::KEY_SPACE).is_down()) {
            pressedstart = current_time;
            effect       = 1;
        }
        double t = current_time - pressedstart;

        if (effect == 1) {
            double duration = 2.0;
            if (t <= duration) {
                float start_scale = 0.8f;
                float end_scale   = 1.2f;

                model_scale = start_scale + (end_scale - start_scale) * (t / duration);
            } else {
                model_scale  = 1.2f;
                effect       = 2;
                pressedstart = current_time;
            }
        } else if (effect == 2) {
            glm::vec3 spotlightbase = glm::vec3(1.0f, 0.0f, 1.0f);
            double period           = 1.0;
            double omega            = 2.0 * M_PI / period;

            float intensity = 0.5f + 0.5f * sin(omega * t);
            spotlight_color = spotlightbase * intensity;
            if (t >= 5.0) {
                effect       = 3;
                pressedstart = current_time;
            }
        } else if (effect == 3) {
            double duration = 5.0;
            if (t <= duration) {
                float start_scale = 1.2f;
                float end_scale   = 0.8f;

                model_scale = start_scale + (end_scale - start_scale) * (t / duration);
            } else {
                model_scale     = 0.8f;
                spotlight_color = glm::vec3(5.0f);
                effect          = 0;
                pressedstart    = -1;
            }
        }

    }

    void MainController::update() {
        update_camera();
        update_lighting();
        playgame();
    }

    void MainController::begin_draw() {
        engine::graphics::OpenGL::clear_buffers();

        auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();

        if (!graphics->antialiasing()) {
            graphics->clear_buffers();

        }

    }

    void MainController::draw_skybox() {
        auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
        auto skybox    = resources->skybox("mall_skybox");
        auto shader    = resources->shader("skybox");
        auto graphics  = engine::core::Controller::get<engine::graphics::GraphicsController>();
        graphics->draw_skybox(shader, skybox);
    }

    void MainController::draw() {
        auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();

        if (graphics->antialiasing()) {

            graphics->antialiasing()->begin();
        }

        draw_skybox();
        draw_dancegame();

        if (graphics->antialiasing()) {
            graphics->antialiasing()->end();
        }

    }

    void MainController::end_draw() {
        auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
        platform->swap_buffers();

    }

}


