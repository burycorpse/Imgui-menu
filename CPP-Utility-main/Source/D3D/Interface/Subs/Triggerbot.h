#pragma once
#include "Global.h"
#include "../Core/Gui.h"

namespace app::ui::subs
{
    inline bool g_trigger_enabled = false;
    inline int g_trigger_key = 0;
    inline bool g_trigger_binding = false;

    inline int g_trigger_delay = 10;
    inline float g_trigger_hitchance = 80.0f;

    inline bool g_trigger_visible_check = true;
    inline bool g_trigger_hitboxes_selected[] = { true, true, false };

    inline void draw_triggerbot_tab()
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

        if (gui::begin_child("Triggerbot", ImVec2(child_width, child_height)))
        {
            gui::checkbox_hotkey("Enabled", &g_trigger_enabled, &g_trigger_key, &g_trigger_binding);

            gui::slider_int("Shot Delay", &g_trigger_delay, 0, 1000, "%d ms");
            gui::slider_float("Hitchance", &g_trigger_hitchance, 0.0f, 100.0f, "%.0f%%");

            gui::checkbox_hotkey("Visible Check", &g_trigger_visible_check, nullptr, nullptr);
        }
        gui::end_child();

        ImGui::SameLine(0.0f, 10.0f);

        if (gui::begin_child("Filter", ImVec2(child_width, child_height)))
        {
            ImGui::Text("Active Hitboxes");
            static const char* hitboxes[] = { "Head", "Chest", "Arms" };
            gui::combo_multi("##trigger_hitbox", g_trigger_hitboxes_selected, hitboxes, 3);
        }
        gui::end_child();

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(10);
    }
}
