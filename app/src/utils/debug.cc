// SPDX-License-Identifier: MJT

#include "./debug.hh"

#include <GLES3/gl32.h>
#include <SDL3/SDL.h>

namespace {
  void GL_APIENTRY gfx_debug_callback(GLenum source, GLenum type, GLuint id,
                                      GLenum severity, GLsizei length,
                                      const GLchar *message,
                                      const void *userParam) {
    DEBUG_LOG_ERROR("Gfx error: %s", message);
  }
} // namespace

namespace Debug {
  void gfx_enable_debug() {
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(&gfx_debug_callback, nullptr);
  }
} // namespace Debug
