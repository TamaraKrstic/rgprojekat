//
// Created by tamara on 10/14/25.
//

#include <glad/glad.h>

#include "engine/graphics/Antialiasing.hpp"

#include <stdexcept>
#include <spdlog/spdlog.h>

namespace engine::graphics {
    void Antialiasing::initialize(int width, int height, int samples) {
        destroy();

        m_width   = width;
        m_height  = height;
        m_samples = samples;

        glGenFramebuffers(1, &m_fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, m_texture);
        glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, m_samples, GL_RGB, width, height, GL_TRUE);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, m_texture, 0);

        glGenRenderbuffers(1, &m_rbo);
        glBindRenderbuffer(GL_RENDERBUFFER, m_rbo);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_DEPTH24_STENCIL8, width, height);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_rbo);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            throw std::runtime_error("Framebuffer is not complete");
            spdlog::info("Framebuffer is not complete");
        }

        glGenFramebuffers(1, &m_resolve_fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, m_resolve_fbo);

        glGenTextures(1, &m_resolve_texture);
        glBindTexture(GL_TEXTURE_2D, m_resolve_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_resolve_texture, 0);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            throw std::runtime_error("Framebuffer is not complete");
            spdlog::info("Framebuffer is not complete");
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        spdlog::info("Antialiasing FBO size: {} x {}", width, height);
    }

    void Antialiasing::begin() {
        glViewport(0, 0, m_width, m_height);
        glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    }

    void Antialiasing::end() {
        spdlog::info("Antialiasing::end() - Start resolving MSAA framebuffer");
        glBindFramebuffer(GL_READ_FRAMEBUFFER, m_fbo);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_resolve_fbo);
        spdlog::info("Blitting from MSAA FBO to resolve FBO");

        glBlitFramebuffer(
                0, 0, m_width, m_height,
                0, 0, m_width, m_height,
                GL_COLOR_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glBindFramebuffer(GL_READ_FRAMEBUFFER, m_resolve_fbo);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glViewport(0, 0, m_width, m_height);

        spdlog::info("Blitting from resolve FBO to default framebuffer");

        glBlitFramebuffer(
                0, 0, m_width, m_height,
                0, 0, m_width, m_height,
                GL_COLOR_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        spdlog::info("Antialiasing::end() - Done");

    }

    void Antialiasing::resize(int width, int height) {
        destroy();
        initialize(width, height, m_samples);
    }

    void Antialiasing::destroy() {
        if (m_texture) {
            glDeleteTextures(1, &m_texture);
        }
        if (m_fbo) {
            glDeleteFramebuffers(1, &m_fbo);
        }
        if (m_resolve_fbo) {
            glDeleteFramebuffers(1, &m_resolve_fbo);
        }
        if (m_resolve_texture) {
            glDeleteTextures(1, &m_resolve_texture);
        }
        if (m_rbo) {
            glDeleteRenderbuffers(1, &m_rbo);
        }
        m_texture = m_resolve_texture = m_resolve_fbo = m_rbo = m_fbo = 0;
    }

}
