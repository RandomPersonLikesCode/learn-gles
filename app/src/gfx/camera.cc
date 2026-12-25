// SPDX-License-Identfier: MIT

#include "./camera.hh"

#include "../platform/display.hh"

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

namespace {
  glm::mat4 view;
  glm::mat4 projection;
} // namespace

// TODO: add basic movement and look around

namespace Gfx::Camera {
  void create() {
    view = glm::translate(glm::mat4(1.0F), glm::vec3(0.0F, 0.0F, -30.0F));
    projection =
        glm::perspective(glm::radians(45.0F),
                         Platform::Display::get_aspect_ratio(), 0.1F, 100.0F);
  }

  glm::mat4 &get_view_matrix() { return view; }

  glm::mat4 &get_projection_matrix() { return projection; }
} // namespace Gfx::Camera
