//
// Created by tamara on 10/14/25.
//

#include <glad/glad.h>

#include "engine/graphics/Antialiasing.hpp"

namespace engine::graphics {
    void Antialiasing::initialize(int width, int height, int samples) {
        m_width   = width;
        m_height  = height;
        m_samples = samples;

        glGenFramebuffers(1, &m_fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, m_texture);
        glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, m_samples, GL_RGB, width, height, GL_TRUE);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, 0);

    }

}
