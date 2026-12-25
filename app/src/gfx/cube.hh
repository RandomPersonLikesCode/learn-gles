// SPDX-License-Identifier: MIT

#pragma once

#include <glm/ext/matrix_float4x4.hpp>

namespace Gfx::Cube {
  void create();
  void render();
  void destroy();

  glm::mat4 &get_model_matrix();
} // namespace Gfx::Cube
