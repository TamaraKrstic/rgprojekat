//
// Created by tamara on 10/14/25.
//

#ifndef ANTIALIASING_HPP
#define ANTIALIASING_HPP
#include "../../../libs/glfw/src/internal.h"

namespace engine::graphics {
    class Antialiasing {
    public:
        void initialize(int width, int height, int samples = 4);

        void resize(int width, int height);

        void begin();

        void end();

        void destroy();

    private:
        GLuint m_fbo             = 0;
        GLuint m_rbo             = 0;
        GLuint m_texture         = 0;
        GLuint m_resolve_fbo     = 0;
        GLuint m_resolve_texture = 0;

        int m_width   = 0;
        int m_height  = 0;
        int m_samples = 4;

    };
}

#endif //ANTIALIASING_HPP
