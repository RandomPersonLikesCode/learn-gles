// SPDX-License-Identifier: MIT

#include "./gfx.hh"

#include "../platform/display.hh"
#include "./shader_program.hh"
#include "./triangle.hh"

#include <GLES3/gl32.h>

namespace {
  Gfx::ShaderProgram triangle_shader;
}

namespace Gfx {
  void create() {
    auto window_size = Platform::Display::get_dimension_in_px();

    glEnable(GL_DEPTH_TEST);

    glViewport(0, 0, window_size.width, window_size.height);
    glClearColor(0.0F, 0.0F, 0.0F, 1.0F);

    triangle_shader.create("shaders/vertex.glsl", "shaders/fragment.glsl");
    Triangle::create();
  }

  void render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    triangle_shader.use_program();
    Triangle::render();
  }

  void destroy() {
    triangle_shader.destroy();
    Triangle::destroy();
  }
} // namespace Gfx
