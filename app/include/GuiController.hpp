//
// Created by tamara on 6/28/25.
//

#ifndef GUICONTROLLER_HPP
#define GUICONTROLLER_HPP
#include <engine/core/Controller.hpp>

#include <spdlog/fmt/bundled/core.h>

namespace app {

    class GUIController : public::engine::core::Controller {
    public:
        std::string_view name() const override {
            return "app::GUIController";
        }

    private:
        void initialize() override;

        void poll_events() override;

        void draw() override;

    };

} // app

#endif //GUICONTROLLER_HPP
