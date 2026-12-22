// SPDX-License-Identifier: MIT

#include "./event_handler.hh"

#include "imgui_impl_sdl3.h"

#include <SDL3/SDL.h>

namespace {
  SDL_Event events_g;
  bool is_app_running = true;
} // namespace

namespace Platform::EventHandler {
  void handle_events() {
    while (SDL_PollEvent(&events_g)) {
      ImGui_ImplSDL3_ProcessEvent(&events_g);

      switch (events_g.type) {
        case SDL_EVENT_QUIT:
          is_app_running = false;

          break;
        case SDL_EVENT_KEY_DOWN:
          if (events_g.key.scancode == SDL_SCANCODE_AC_BACK) {
            is_app_running = false;
          }

          break;
        default:
          break;
      }
    }
  }

  bool is_running() { return is_app_running; }
} // namespace Platform::EventHandler
