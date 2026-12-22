// SPDX-License-Identifier: MIT

#pragma once

#include <SDL3/SDL.h>

#define DEBUG_LOG_ERROR(msg, ...)                                              \
  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, msg, __VA_ARGS__);

namespace Debug {
  void gfx_enable_debug();
}
