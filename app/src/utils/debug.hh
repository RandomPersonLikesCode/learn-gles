// SPDX-License-Identifier: MIT

#pragma once

#include <SDL3/SDL.h>

#ifndef NDEBUG
#  define DEBUG_LOG_ERROR(msg, ...)                                            \
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, msg, __VA_ARGS__);
#else
#  define DEBUG_LOG_ERROR(msg, ...) ((void)0)
#endif

namespace Debug {
  void gfx_enable_debug();
}
