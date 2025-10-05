#ifndef MAINCONTROLLER_HPP
#define MAINCONTROLLER_HPP

#include <engine/core/Controller.hpp>

namespace app {

    class MainController : public engine::core::Controller {
    private:
        float spotlight_cutoff_deg = 20.0f;
        float spotlight_outer_deg  = 25.0f;

    public:
        void initialize() override;

        bool loop() override;

        void draw_dancegame();

        void update_camera();

        void update_lighting();

        void update() override;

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
