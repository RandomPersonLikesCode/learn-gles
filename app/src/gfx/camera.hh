// SPDX-License-Identifier: MIT

#pragma once

#include <glm/ext/matrix_float4x4.hpp>

namespace Gfx::Camera {
  void create();

  glm::mat4 &get_view_matrix();
  glm::mat4 &get_projection_matrix();
} // namespace Gfx::Camera
