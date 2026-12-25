// SPDX-License-Identifier: MIT

#include "./gfx.hh"

#include "../platform/display.hh"
#include "./camera.hh"
#include "./cube.hh"
#include "./shader_program.hh"

#include <GLES3/gl32.h>
#include <glm/gtc/type_ptr.hpp>

namespace {
  Gfx::ShaderProgram primary_shader;
}

namespace Gfx {
  void create() {
    glEnable(GL_DEPTH_TEST);

    auto window_size = Platform::Display::get_dimension_in_px();
    glViewport(0, 0, window_size.width, window_size.height);
    glClearColor(0.0F, 0.0F, 0.0F, 1.0F);

    Camera::create();

    primary_shader.create("shaders/vertex.glsl", "shaders/fragment.glsl");
    Cube::create();
  }

  void render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    primary_shader.use_program();

    primary_shader.send_mat4("model", glm::value_ptr(Cube::get_model_matrix()));
    primary_shader.send_mat4("view", glm::value_ptr(Camera::get_view_matrix()));
    primary_shader.send_mat4("projection",
                             glm::value_ptr(Camera::get_projection_matrix()));

    Cube::render();
  }

  void destroy() {
    primary_shader.destroy();
    Cube::destroy();
  }
} // namespace Gfx
