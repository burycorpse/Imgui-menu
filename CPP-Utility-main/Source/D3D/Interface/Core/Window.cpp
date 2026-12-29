#include "Window.h"
#include "Gui.h"
#include "../Subs/Visuals.h"
#include "../Subs/Aiming.h"
#include "../Subs/Triggerbot.h"
#include "../Subs/Exploits.h"
#include "../Subs/Settings.h"
#include <string>

namespace app::ui
{
    static int g_active_tab = 3;
    static int g_target_tab = 3;
    static float g_tab_alpha = 1.0f;

    void Window::draw()
    {
        static float g_menu_alpha = 0.0f;
        if (ImGui::IsWindowAppearing())
        {
            g_menu_alpha = 0.0f;
            g_tab_alpha = 1.0f;
        }
        g_menu_alpha = ImMin(g_menu_alpha + ImGui::GetIO().DeltaTime * 6.0f, 1.0f);

        if (g_active_tab != g_target_tab)
        {
            g_tab_alpha = ImMax(g_tab_alpha - ImGui::GetIO().DeltaTime * 12.0f, 0.0f);
            if (g_tab_alpha <= 0.0f)
            {
                g_active_tab = g_target_tab;
            }
        }
        else
        {
            g_tab_alpha = ImMin(g_tab_alpha + ImGui::GetIO().DeltaTime * 12.0f, 1.0f);
        }

        ImGui::SetNextWindowSize(ImVec2(750.0f, 515.0f), ImGuiCond_Always);

        ImGui::PushStyleColor(ImGuiCol_WindowBg, Color(0x0A0A0B).pack());
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 12.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, g_menu_alpha);

        if (ImGui::Begin("archive_window", nullptr,
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoScrollbar))
        {
            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            ImVec2 win_pos = ImGui::GetWindowPos();
            ImVec2 win_size = ImGui::GetWindowSize();

            float hdr_h = 30.0f;
            float header_y = win_pos.y + hdr_h;

            draw_list->PushClipRect(win_pos, ImVec2(win_pos.x + win_size.x, win_pos.y + win_size.y), false);

            draw_list->AddRectFilled(
                win_pos,
                ImVec2(win_pos.x + win_size.x, header_y),
                Color(0x1B1B1D).pack()
            );

            draw_list->AddLine(
                ImVec2(win_pos.x, header_y),
                ImVec2(win_pos.x + win_size.x, header_y),
                Color(0x919C9E).pack(),
                1.5f
            );

            draw_header();

            draw_list->PopClipRect();

            ImGui::SetCursorScreenPos(ImVec2(win_pos.x + 16.0f, win_pos.y + hdr_h + 12.0f));

            draw_tab_contents();
        }

        ImGui::End();

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(1);
    }

    void Window::draw_header()
    {
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 win_pos = ImGui::GetWindowPos();
        ImVec2 win_size = ImGui::GetWindowSize();
        float hdr_h = 32.0f;
        float header_y = win_pos.y + hdr_h;

        float text_y = win_pos.y + (hdr_h - ImGui::GetTextLineHeight()) * 0.5f;
        draw_list->AddText(ImVec2(win_pos.x + 16.0f, text_y), Color(0x7D8F91).pack(), "archive");

        const char* tabs[] = { "Aiming", "Triggerbot", "Exploits", "Visuals", "Settings", "Editor", "HTTP" };
        int tab_count = 7;

        float tab_area_right = win_pos.x + win_size.x - 16.0f;
        float tab_spacing = 16.0f;

        float total_tabs_width = 0.0f;
        for (int i = 0; i < tab_count; i++)
        {
            total_tabs_width += ImGui::CalcTextSize(tabs[i]).x;
            if (i < tab_count - 1)
                total_tabs_width += tab_spacing;
        }

        float tab_x = tab_area_right - total_tabs_width;

        ImGuiStorage* storage = ImGui::GetStateStorage();

        for (int i = 0; i < tab_count; i++)
        {
            ImVec2 text_size = ImGui::CalcTextSize(tabs[i]);
            ImVec2 tab_min = ImVec2(tab_x - 4.0f, win_pos.y);
            ImVec2 tab_max = ImVec2(tab_x + text_size.x + 4.0f, header_y);

            ImVec2 mouse_pos = ImGui::GetIO().MousePos;
            bool hovered = (mouse_pos.x >= tab_min.x && mouse_pos.x <= tab_max.x &&
                            mouse_pos.y >= tab_min.y && mouse_pos.y <= tab_max.y);

            if (hovered && ImGui::IsMouseClicked(0))
                g_target_tab = i;

            ImGuiID anim_id = ImGui::GetID(tabs[i]);
            float anim = storage->GetFloat(anim_id, (g_target_tab == i) ? 1.0f : 0.0f);
            float target = (g_target_tab == i) ? 1.0f : 0.0f;
            float speed = 8.0f;
            
            if (anim != target)
            {
                float dt = ImGui::GetIO().DeltaTime;
                if (anim < target)
                    anim = ImMin(anim + dt * speed, target);
                else
                    anim = ImMax(anim - dt * speed, target);
                storage->SetFloat(anim_id, anim);
            }

            ImU32 unchecked_col = hovered ? IM_COL32(170, 170, 170, 255) : IM_COL32(111, 111, 115, 255);
            ImU32 checked_col = IM_COL32(255, 255, 255, 255);
            ImU32 text_color = gui::lerp_color(unchecked_col, checked_col, anim);

            draw_list->AddText(ImVec2(tab_x, text_y), text_color, tabs[i]);

            if (anim > 0.0f)
            {
                ImU32 line_color = IM_COL32(184, 246, 255, (int)(anim * 255.0f));
                draw_list->AddLine(
                    ImVec2(tab_x, header_y - 6.0f),
                    ImVec2(tab_x + text_size.x, header_y - 6.0f),
                    line_color,
                    1.5f
                );
            }

            tab_x += text_size.x + tab_spacing;
        }
    }

    void Window::draw_tab_contents()
    {
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * g_tab_alpha);
        switch (g_active_tab)
        {
        case 0:
            subs::draw_aiming_tab();
            break;
        case 1:
            subs::draw_triggerbot_tab();
            break;
        case 2:
            subs::draw_exploits_tab();
            break;
        case 3:
            subs::draw_visuals_tab();
            break;
        case 4:
            subs::draw_settings_tab();
            break;
        default:
            break;
        }
        ImGui::PopStyleVar();
    }
}
