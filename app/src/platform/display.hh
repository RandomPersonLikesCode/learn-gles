// SPDX-License-Identifier: MIT

#pragma once

#include <SDL3/SDL.h>

namespace Platform::Display {
  struct Dimension {
    int width;
    int height;
  };

  [[nodiscard]]
  bool create(const char *title, int width, int height);
  void destroy();

  void swap_window();
  Dimension get_dimension_in_px();
} // namespace Platform::Display
