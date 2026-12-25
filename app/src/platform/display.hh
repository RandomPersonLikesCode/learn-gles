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

  float get_scaling();
  Dimension get_dimension_in_px();
  float get_aspect_ratio();
  SDL_Window *get_window();
  SDL_GLContext get_context();
} // namespace Platform::Display
