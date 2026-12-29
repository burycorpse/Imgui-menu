#pragma once
#include "Global.h"
#include "../Core/Gui.h"

namespace app::ui::subs
{
    inline float g_menu_accent_color[4] = { 0.72f, 0.97f, 1.0f, 1.0f };
    inline bool g_rainbow_bar = false;
    inline int g_config_select = 0;

    inline void draw_settings_tab()
    {
        float available_width = ImGui::GetContentRegionAvail().x;
        float child_width = (available_width - 10.0f) * 0.5f;
        float child_height = ImGui::GetContentRegionAvail().y;

        ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(56, 55, 60, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(64, 64, 69, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(74, 74, 79, 255));
        ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(62, 62, 65, 255));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, IM_COL32(186, 247, 254, 255));
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, IM_COL32(186, 247, 254, 255));
        ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(24, 24, 24, 255));
        ImGui::PushStyleColor(ImGuiCol_Header, IM_COL32(32, 32, 34, 255));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, IM_COL32(186, 247, 254, 100));
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, IM_COL32(186, 247, 254, 200));

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.0f);

        if (gui::begin_child("Configuration", ImVec2(child_width, child_height)))
        {
            ImGui::Text("Config File");
            static const char* config_files[] = { "Default", "Legit", "Rage", "HvH" };
            gui::combo_single("##config_select", &g_config_select, config_files, 4);

            ImGui::Spacing();
            if (ImGui::Button("Load Config", ImVec2(ImGui::GetContentRegionAvail().x, 22.0f)))
            {
            }
            if (ImGui::Button("Save Config", ImVec2(ImGui::GetContentRegionAvail().x, 22.0f)))
            {
            }
        }
        gui::end_child();

        ImGui::SameLine(0.0f, 10.0f);

        if (gui::begin_child("Interface", ImVec2(child_width, child_height)))
        {
            bool dummy_accent_enabled = true;
            gui::checkbox_color("Accent Color", &dummy_accent_enabled, g_menu_accent_color);

            gui::checkbox_hotkey("Rainbow Bar", &g_rainbow_bar, nullptr, nullptr);
        }
        gui::end_child();

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(10);
    }
}
