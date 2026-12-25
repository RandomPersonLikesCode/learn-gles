// SPDX-License-Identifier: MIT

#include "./display.hh"

#include "../utils/debug.hh"

#include <SDL3/SDL.h>
#include <SDL3/SDL_assert.h>

namespace {
  SDL_Window *window_g;
  SDL_GLContext context_g;
} // namespace

namespace Platform::Display {
  [[nodiscard]]
  bool create(const char *title, int width, int height) {
    // Avoid double init
    // When window/context is not nullptr in the second
    // call, it evaluates to false
    SDL_assert((window_g == nullptr || context_g == nullptr) &&
               "display is double-initialized");

    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

#ifndef NDEBUG
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif

    if (!SDL_Init(SDL_INIT_VIDEO)) {
      DEBUG_LOG_ERROR("Failed to create video: %s", SDL_GetError());
      return false;
    }

    window_g = SDL_CreateWindow(title, width, height,
                                SDL_WINDOW_FULLSCREEN | SDL_WINDOW_OPENGL);

    if (window_g == nullptr) {
      DEBUG_LOG_ERROR("Failed to create window: %s", SDL_GetError());
      return false;
    }

    context_g = SDL_GL_CreateContext(window_g);

    if (context_g == nullptr) {
      DEBUG_LOG_ERROR("Failed to create context: %s", SDL_GetError());
      return false;
    }

    SDL_GL_MakeCurrent(window_g, context_g);
    SDL_GL_SetSwapInterval(1); // Enable VSync

    return true;
  }

  void destroy() {
    SDL_GL_MakeCurrent(nullptr, nullptr);
    SDL_GL_DestroyContext(context_g);
    SDL_DestroyWindow(window_g);
    SDL_Quit();
  }

  void swap_window() { SDL_GL_SwapWindow(window_g); }

  float get_scaling() {
    return SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
  }

  Dimension get_dimension_in_px() {
    int width = 0;
    int height = 0;

    SDL_GetWindowSizeInPixels(window_g, &width, &height);

    return {
      .width = width,
      .height = height,
    };
  }

  float get_aspect_ratio() {
    auto dimension = get_dimension_in_px();

    return dimension.width / dimension.height;
  }

  SDL_Window *get_window() { return window_g; }

  SDL_GLContext get_context() { return context_g; }
} // namespace Platform::Display
