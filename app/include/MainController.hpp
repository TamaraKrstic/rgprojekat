#ifndef MAINCONTROLLER_HPP
#define MAINCONTROLLER_HPP

#include <engine/core/Controller.hpp>
#include<glm/glm.hpp>

namespace app {

    class MainController : public engine::core::Controller {
    private:
        float spotlight_cutoff_deg    = 20.0f;
        float spotlight_outer_deg     = 25.0f;
        double pressedstart           = -1.0;
        int effect                    = 0;
        float model_scale             = 0.8f;
        glm::vec3 spotlight_color     = glm::vec3(5.0f);
        bool dir_light_enabled        = true;
        glm::vec3 dir_light_direction = glm::vec3(-0.2f, -1.0f, -0.3f);

        glm::vec3 dir_light_ambient  = glm::vec3(0.2f);
        glm::vec3 dir_light_diffuse  = glm::vec3(0.7f);
        glm::vec3 dir_light_specular = glm::vec3(0.4f);

    public:
        void initialize() override;

        bool loop() override;

        void draw_dancegame();

        void update_camera();

        void update_lighting();

        void playgame();

        void update() override;

        bool &get_directional_light_enabled() {
            return dir_light_enabled;
        }

        glm::vec3 &get_directional_light_diffuse() {
            return dir_light_diffuse;
        }

        glm::vec3 &get_directional_light_specular() {
            return dir_light_specular;
        }

        glm::vec3 &get_ambient_light() {
            return dir_light_ambient;
        }

        glm::vec3 &get_dirdirection() {
            return dir_light_direction;
        }

        void begin_draw() override;

        void draw_skybox();

        void draw() override;

        void end_draw() override;

        std::string_view name() const override {
            return "app::MainController";
        }

    private:
        bool camera_initialized = false;
    };

} // namespace app

#endif //MAINCONTROLLER_HPP
