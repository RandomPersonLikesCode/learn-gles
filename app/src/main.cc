// SPDX-License-Identifier: MIT

#include "./gfx/gfx.hh"
#include "./platform/display.hh"
#include "./platform/event_handler.hh"
#include "./utils/debug.hh"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
  if (!Platform::Display::create("Game Template", 800, 600)) {
    SDL_Log("Failed to create display");

    Platform::Display::destroy();
    return 1;
  }

  Debug::gfx_enable_debug();

  Gfx::create();

  while (Platform::EventHandler::is_running()) {
    Platform::EventHandler::handle_events();

    Gfx::render();

    Platform::Display::swap_window();
  }

  Gfx::destroy();
  Platform::Display::destroy();
  return 0;
}
