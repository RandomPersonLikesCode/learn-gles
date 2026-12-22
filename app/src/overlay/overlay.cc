// SPDX-License-Identifier: MIT

#include "./overlay.hh"

#include "../platform/display.hh"
#include "fonts/inter_regular.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"

namespace Overlay {
  namespace Dp = Platform::Display;

  void create() {
    float scaling = Dp::get_scaling() * 0.85F;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO &io = ImGui::GetIO();
    ImFont *inter_font = io.Fonts->AddFontFromMemoryCompressedTTF(
        inter_regular_compressed_data, inter_regular_compressed_size, 18.0F);

    ImGuiStyle &style = ImGui::GetStyle();
    style.ScaleAllSizes(scaling);
    style.FontScaleDpi = scaling;
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForOpenGL(Dp::get_window(), Dp::get_context());
    ImGui_ImplOpenGL3_Init("#version 300 es");
  }

  void destroy() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
  }

  void update() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::ShowDemoWindow();
  }

  void render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  }
} // namespace Overlay
