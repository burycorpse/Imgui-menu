#pragma once
#include "Global.h"
#include "../Core/Gui.h"

namespace app::ui::subs
{
    inline bool g_players_enabled = true;
    inline int g_players_key = 0;
    inline bool g_players_binding = false;
    
    inline bool g_box_enabled = true;
    inline float g_box_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline bool g_box_outlines = true;
    inline float g_box_outlines_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline int g_box_type = 0;
    
    inline bool g_name_enabled = true;
    inline float g_name_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    inline bool g_tool_enabled = true;
    inline float g_tool_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    inline bool g_skeletons_enabled = true;
    inline float g_skeletons_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline bool g_skeletons_gradient = true;
    inline float g_skeletons_gradient_color1[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline float g_skeletons_gradient_color2[4] = { 0.49f, 0.83f, 0.91f, 1.0f };
    inline bool g_skeletons_animated = false;
    inline int g_skeletons_animated_key = 0;
    inline bool g_skeletons_animated_binding = false;
    inline bool g_skeletons_smart = false;
    inline int g_skeletons_smart_key = 0;
    inline bool g_skeletons_smart_binding = false;
    inline bool g_skeletons_outlines = false;
    inline int g_skeletons_outlines_key = 0;
    inline bool g_skeletons_outlines_binding = false;
    inline float g_skeletons_thickness = 2.00f;
    
    inline bool g_healthbar_enabled = false;
    inline float g_healthbar_color[4] = { 0.0f, 1.0f, 0.2f, 1.0f };
    
    inline bool g_tracers_enabled = true;
    inline float g_tracers_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    inline bool g_head_dot_enabled = true;
    inline float g_head_dot_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline float g_head_dot_size = 4.4f;
    
    inline bool g_distance_enabled = true;
    inline float g_distance_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    inline bool g_multipoint_enabled = false;
    inline float g_multipoint_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    inline bool g_visible_enabled = false;
    inline bool g_visible_switch = true;
    inline int g_visible_switch_key = 0;
    inline bool g_visible_switch_binding = false;
    inline float g_visible_color[4] = { 0.0f, 1.0f, 0.2f, 1.0f };
    
    inline bool g_friendly_enabled = false;
    inline float g_friendly_color[4] = { 0.0f, 1.0f, 0.2f, 1.0f };
    
    inline bool g_target_enabled = true;
    inline float g_target_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    inline bool g_local_player_enabled = false;
    inline int g_local_player_key = 0;
    inline bool g_local_player_binding = false;
    inline float g_render_distance = 2500.0f;
    inline int g_humanization_easing = 3;
    inline int g_humanization_direction = 1;
    inline float g_humanization_points[13] = {
        0.0000f, 0.2297f, 0.4213f, 0.5781f, 0.7037f, 0.8015f, 0.8750f,
        0.9277f, 0.9630f, 0.9844f, 0.9954f, 0.9994f, 1.0000f
    };

    inline void draw_visuals_tab()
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

        if (gui::begin_child("Players", ImVec2(child_width, child_height)))
        {
            gui::checkbox_hotkey("Enabled", &g_players_enabled, &g_players_key, &g_players_binding);
            
            gui::checkbox_color("Box", &g_box_enabled, g_box_color);
            if (gui::begin_sub_group(g_box_enabled))
            {
                ImGui::PushID("BoxSub");
                
                gui::checkbox_color("Box Outlines", &g_box_outlines, g_box_outlines_color);
                
                ImGui::Text("Box Type");
                static const char* box_types[] = { "Corner", "Full", "3D" };
                gui::combo_single("##box_type", &g_box_type, box_types, 3);

                ImGui::Text("Multi Select Example");
                static bool multi_example_selected[] = { true, false, false };
                static const char* multi_example_items[] = { "Outline", "Fill", "Gradient" };
                gui::combo_multi("##multi_example", multi_example_selected, multi_example_items, 3);
                
                ImGui::PopID();
                gui::end_sub_group();
            }

            gui::checkbox_color("Name", &g_name_enabled, g_name_color);
            gui::checkbox_color("Tool", &g_tool_enabled, g_tool_color);

            gui::checkbox_color("Skeletons", &g_skeletons_enabled, g_skeletons_color);
            if (gui::begin_sub_group(g_skeletons_enabled))
            {
                ImGui::PushID("SkeletonsSub");
                
                gui::checkbox_double_color("Gradient", &g_skeletons_gradient, g_skeletons_gradient_color1, g_skeletons_gradient_color2);
                
                gui::checkbox_hotkey("Animated", &g_skeletons_animated, &g_skeletons_animated_key, &g_skeletons_animated_binding);
                gui::checkbox_hotkey("Smart Skeletons", &g_skeletons_smart, &g_skeletons_smart_key, &g_skeletons_smart_binding);
                gui::checkbox_hotkey("Skeleton Outlines", &g_skeletons_outlines, &g_skeletons_outlines_key, &g_skeletons_outlines_binding);
                
                gui::slider_float("Thickness", &g_skeletons_thickness, 1.0f, 5.0f, "%.2f");
                
                ImGui::PopID();
                gui::end_sub_group();
            }

            gui::checkbox_color("Healthbar", &g_healthbar_enabled, g_healthbar_color);
            gui::checkbox_color("Tracers", &g_tracers_enabled, g_tracers_color);
        }
        gui::end_child();

        ImGui::SameLine(0.0f, 10.0f);

        if (gui::begin_child("Extras", ImVec2(child_width, child_height)))
        {
            gui::checkbox_color("Head Dot", &g_head_dot_enabled, g_head_dot_color);
            if (gui::begin_sub_group(g_head_dot_enabled))
            {
                ImGui::PushID("HeadDotSub");
                
                gui::slider_float("Size", &g_head_dot_size, 1.0f, 10.0f, "%.1f");
                
                ImGui::PopID();
                gui::end_sub_group();
            }

            gui::checkbox_color("Distance", &g_distance_enabled, g_distance_color);
            gui::checkbox_color("Multipoint", &g_multipoint_enabled, g_multipoint_color);

            gui::humanization(
                "Easing", &g_humanization_easing, &g_humanization_direction,
                g_humanization_points, IM_ARRAYSIZE(g_humanization_points)
            );

            gui::checkbox_color("Visible", &g_visible_enabled, g_visible_color);
            if (gui::begin_sub_group(g_visible_enabled))
            {
                ImGui::PushID("VisibleSub");
                
                gui::checkbox_hotkey("Switch", &g_visible_switch, &g_visible_switch_key, &g_visible_switch_binding);
                
                ImGui::PopID();
                gui::end_sub_group();
            }

            gui::checkbox_color("Friendly", &g_friendly_enabled, g_friendly_color);
            gui::checkbox_color("Target", &g_target_enabled, g_target_color);
            
            gui::checkbox_hotkey("Local Player", &g_local_player_enabled, &g_local_player_key, &g_local_player_binding);
            
            gui::slider_float("Render Distance", &g_render_distance, 0.0f, 5000.0f, "%.0fm");
        }
        gui::end_child();

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(10);
    }
}
