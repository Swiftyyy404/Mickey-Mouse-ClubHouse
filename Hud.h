#pragma once
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "State.h"

inline void init_hud(GLFWwindow *window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.FontScaleMain = 1.3f;
    style.WindowRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.WindowPadding = ImVec2(14, 12);
    style.ItemSpacing = ImVec2(8, 6);
    style.FramePadding = ImVec2(8, 5);
    style.WindowBorderSize = 0.0f;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.05f, 0.05f, 0.07f, 0.75f);
    style.Colors[ImGuiCol_Separator] = ImVec4(0.6f, 0.1f, 0.1f, 0.6f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.18f, 0.18f, 0.22f, 1.0f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.45f, 0.12f, 0.12f, 1.0f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.7f, 0.15f, 0.15f, 1.0f);
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

inline bool hud_button(const char* label, bool active) {
    if(active)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.7f, 0.15f, 0.15f, 1.0f));
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * 0.75f);
    bool clicked = ImGui::Button(label, ImVec2(120, 0));
    ImGui::PopFont();
    if(active)
        ImGui::PopStyleColor();
    return clicked;
}

inline void key_row(const char* key, const char* action) {
    ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.3f, 1.0f), key);
    ImGui::SameLine(140);
    ImGui::TextUnformatted(action);
}

inline void draw_hud() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(10, 10));
    ImGui::Begin("CONTROLS", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoMove);

    key_row("W / S", "Move forward / backward");
    key_row("A / D", "Move left / right");
    key_row("Arrow keys", "Turn view");
    key_row("Right mouse", "Drag to look");
    key_row("E", "Interact");
    key_row("Q", "Toggle horror");
    key_row("R", "Switch rooms");
    key_row("Esc", "Quit");

    ImGui::Separator();
    ImGui::TextDisabled("CAMERA");

    if (hud_button("[1] Top", camera_view == CameraView::TOP)) {
        camera_view = CameraView::TOP;
        audio_manager.play_sound("sounds/camera-switch.wav");
    }
    ImGui::SameLine();

    if (hud_button("[2] Front", camera_view == CameraView::FRONT)) {
        camera_view = CameraView::FRONT;
        audio_manager.play_sound("sounds/camera-switch.wav");
    }
    ImGui::SameLine();

    if (hud_button("[3] Side", camera_view == CameraView::SIDE)) {
        camera_view = CameraView::SIDE;
        audio_manager.play_sound("sounds/camera-switch.wav");
    }
    ImGui::SameLine();

    if (hud_button("[4] Perspective", camera_view == CameraView::FIRST_PERSON || camera_view == CameraView::THIRD_PERSON)) {
        camera_view = (camera_view == CameraView::FIRST_PERSON) ? CameraView::THIRD_PERSON : CameraView::FIRST_PERSON;
        audio_manager.play_sound("sounds/camera-switch.wav");
    }
        

    ImGui::Text("Mode: %s",
                camera_view == CameraView::FIRST_PERSON? "First person" :
                camera_view == CameraView::THIRD_PERSON? "Third person" :
                camera_view == CameraView::TOP? "Top":
                camera_view == CameraView::FRONT? "Front":
                "Side");

    ImGui::Text("Room: %s", current_room == Room::KITCHEN ? "Kitchen" : "Bedroom");
    ImGui::Text("Horror: %s", horror_mode ? "ON" : "OFF");

    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

inline void shutdown_hud() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
