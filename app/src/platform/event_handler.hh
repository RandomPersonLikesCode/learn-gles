// SPDX-License-Identifier: MIT

#pragma once

#include <SDL3/SDL.h>

namespace Platform::EventHandler {
  void handle_events();
  bool is_running();
} // namespace Platform::EventHandler
