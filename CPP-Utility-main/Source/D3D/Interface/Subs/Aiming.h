#pragma once
#include "Global.h"
#include "../Core/Gui.h"

namespace app::ui::subs
{
    inline bool g_aim_enabled = false;
    inline int g_aim_key = 0;
    inline bool g_aim_binding = false;

    inline bool g_aim_fov_enabled = false;
    inline float g_aim_fov_color[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
    inline float g_aim_fov = 90.0f;
    inline float g_aim_smooth = 5.0f;

    inline bool g_aim_silent = false;
    inline bool g_aim_rcs = false;
    inline float g_aim_rcs_x = 100.0f;
    inline float g_aim_rcs_y = 100.0f;

    inline bool g_aim_visible_check = false;
    inline bool g_aim_team_check = false;
    inline int g_aim_target_method = 0;

    inline bool g_aim_hitboxes_selected[] = { true, false, false };

    inline void draw_aiming_tab()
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

        if (gui::begin_child("Aimbot", ImVec2(child_width, child_height)))
        {
            gui::checkbox_hotkey("Enabled", &g_aim_enabled, &g_aim_key, &g_aim_binding);

            gui::checkbox_color("Draw FOV", &g_aim_fov_enabled, g_aim_fov_color);
            if (gui::begin_sub_group(g_aim_fov_enabled))
            {
                ImGui::PushID("AimFovSub");
                gui::slider_float("FOV Size", &g_aim_fov, 1.0f, 180.0f, "%.1f");
                ImGui::PopID();
                gui::end_sub_group();
            }

            gui::slider_float("Smoothness", &g_aim_smooth, 1.0f, 30.0f, "%.1f");

            gui::checkbox_hotkey("Silent Aim", &g_aim_silent, nullptr, nullptr);

            gui::checkbox_hotkey("Recoil Control System", &g_aim_rcs, nullptr, nullptr);
            if (gui::begin_sub_group(g_aim_rcs))
            {
                ImGui::PushID("RcsSub");
                gui::slider_float("RCS X", &g_aim_rcs_x, 0.0f, 100.0f, "%.0f%%");
                gui::slider_float("RCS Y", &g_aim_rcs_y, 0.0f, 100.0f, "%.0f%%");
                ImGui::PopID();
                gui::end_sub_group();
            }
        }
        gui::end_child();

        ImGui::SameLine(0.0f, 10.0f);

        if (gui::begin_child("Targeting", ImVec2(child_width, child_height)))
        {
            gui::checkbox_hotkey("Visible Check", &g_aim_visible_check, nullptr, nullptr);
            gui::checkbox_hotkey("Team Check", &g_aim_team_check, nullptr, nullptr);

            ImGui::Text("Target Selection Method");
            static const char* target_methods[] = { "Crosshair Distance", "FOV Distance", "Lowest Health" };
            gui::combo_single("##target_method", &g_aim_target_method, target_methods, 3);

            ImGui::Text("Hitbox Selection");
            static const char* hitboxes[] = { "Head", "Chest", "Pelvis" };
            gui::combo_multi("##hitbox_selection", g_aim_hitboxes_selected, hitboxes, 3);
        }
        gui::end_child();

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(10);
    }
}
