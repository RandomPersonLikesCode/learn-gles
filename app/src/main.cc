// SPDX-License-Identifier: MIT

#include "./gfx/gfx.hh"
#include "./overlay/overlay.hh"
#include "./platform/display.hh"
#include "./platform/event_handler.hh"
#include "./utils/debug.hh"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
  if (!Platform::Display::create("Game Template", 800, 600)) {
    Platform::Display::destroy();
    return 1;
  }

#ifndef NDEBUG
  Debug::gfx_enable_debug();
#endif

  Gfx::create();
  Overlay::create();

  while (Platform::EventHandler::is_running()) {
    Platform::EventHandler::handle_events();

    Overlay::update();

    Gfx::render();
    Overlay::render();

    Platform::Display::swap_window();
  }

  Overlay::destroy();
  Gfx::destroy();
  Platform::Display::destroy();
  return 0;
}
