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

        void draw() override;

        void draw_flower();

    public:
        std::string_view name() const override {
            return "app::MainController";
        }
    };
}
