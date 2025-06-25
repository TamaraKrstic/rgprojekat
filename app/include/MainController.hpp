//
// Created by tamara on 6/18/25.
//

#ifndef MAINCONTROLLER_HPP
#define MAINCONTROLLER_HPP
#include <engine/core/Controller.hpp>

#endif //MAINCONTROLLER_HPP
namespace app {
    class MainController : public engine::core::Controller {
        void initialize() override;

        bool loop() override;

        void draw_backpack();

        void update_camera();

        void update() override;

        void begin_draw() override;

        void draw() override;

        void end_draw() override;

    public:
        std::string_view name() const override {
            return "app::MainController";
        }
    };
}
