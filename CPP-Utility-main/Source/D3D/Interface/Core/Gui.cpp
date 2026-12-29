#include "Gui.h"
#include <string>
#include <cmath>
#include <vector>

namespace app::ui::gui
{
    static constexpr ImU32 col_child_top_bar   = IM_COL32(0x20, 0x20, 0x22, 0xFF);
    static constexpr ImU32 col_header_text     = IM_COL32(0x6F, 0x6F, 0x73, 0xFF);
    static constexpr ImU32 col_accent_rect     = IM_COL32(0xC6, 0xD8, 0xDB, 0xFF);
    static constexpr ImU32 col_child_bg        = IM_COL32(0x18, 0x18, 0x18, 0xFF);
    static constexpr ImU32 col_child_border    = IM_COL32(0x27, 0x26, 0x2B, 0xFF);
    static constexpr ImU32 col_scrollbar_bg    = IM_COL32(0x18, 0x18, 0x18, 0xFF);
    static constexpr ImU32 col_scrollbar_grab  = IM_COL32(0x3A, 0x3A, 0x3E, 0xFF);
    static constexpr ImU32 col_scrollbar_hover = IM_COL32(0x4A, 0x4A, 0x4E, 0xFF);
    static constexpr ImU32 col_scrollbar_active= IM_COL32(0x5A, 0x5A, 0x5E, 0xFF);
    static constexpr ImU32 col_combo_bg         = IM_COL32(0x22, 0x22, 0x24, 0xFF);
    static constexpr ImU32 col_combo_popup_bg   = IM_COL32(0x18, 0x18, 0x18, 0xFF);
    static constexpr ImU32 col_combo_border     = IM_COL32(0x27, 0x27, 0x27, 0xFF);
    static constexpr ImU32 col_combo_hover      = IM_COL32(0x22, 0x22, 0x24, 0xFF);
    static constexpr ImU32 col_combo_selected   = IM_COL32(0x27, 0x27, 0x2A, 0xFF);
    static constexpr ImU32 col_combo_accent     = IM_COL32(0xAE, 0xE4, 0xEB, 0xFF);
    static constexpr ImU32 col_combo_muted      = IM_COL32(0x68, 0x67, 0x6E, 0xFF);

    static constexpr float header_height       = 22.0f;
    static constexpr float accent_width        = 3.0f;
    static constexpr float header_text_pad_x   = 8.0f;

    struct SubGroupInfo
    {
        float start_y;
        float line_x;
        float anim;
    };
    static std::vector<SubGroupInfo> g_sub_groups;

    ImU32 lerp_color(ImU32 col_a, ImU32 col_b, float t)
    {
        int r_a = (col_a >> 0) & 0xFF;
        int g_a = (col_a >> 8) & 0xFF;
        int b_a = (col_a >> 16) & 0xFF;
        int a_a = (col_a >> 24) & 0xFF;

        int r_b = (col_b >> 0) & 0xFF;
        int g_b = (col_b >> 8) & 0xFF;
        int b_b = (col_b >> 16) & 0xFF;
        int a_b = (col_b >> 24) & 0xFF;

        int r = r_a + (int)((r_b - r_a) * t);
        int g = g_a + (int)((g_b - g_a) * t);
        int b = b_a + (int)((b_b - b_a) * t);
        int a = a_a + (int)((a_b - a_a) * t);

        return IM_COL32(r, g, b, a);
    }

    static const char* get_key_name(int key)
    {
        if (key == 0)
            return "[-]";
        if (key == ImGuiKey_MouseLeft)
            return "M1";
        if (key == ImGuiKey_MouseRight)
            return "M2";
        if (key == ImGuiKey_MouseMiddle)
            return "M3";
        if (key == ImGuiKey_MouseX1)
            return "M4";
        if (key == ImGuiKey_MouseX2)
            return "M5";

        const char* name = ImGui::GetKeyName((ImGuiKey)key);
        if (name)
        {
            if (strcmp(name, "LeftShift") == 0) return "LShift";
            if (strcmp(name, "RightShift") == 0) return "RShift";
            if (strcmp(name, "LeftCtrl") == 0) return "LCtrl";
            if (strcmp(name, "RightCtrl") == 0) return "RCtrl";
            if (strcmp(name, "LeftAlt") == 0) return "LAlt";
            if (strcmp(name, "RightAlt") == 0) return "RAlt";
            return name;
        }
        return "?";
    }

    bool begin_child(const char* label, const ImVec2& size)
    {
        ImGuiWindow* parent_window = ImGui::GetCurrentWindow();
        if (parent_window->SkipItems)
            return false;

        g_sub_groups.clear();

        ImVec2 actual_size = size;
        if (actual_size.x <= 0.0f)
            actual_size.x = ImGui::GetContentRegionAvail().x;
        if (actual_size.y <= 0.0f)
            actual_size.y = ImGui::GetContentRegionAvail().y;

        ImGui::BeginGroup();

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 cursor_screen = ImGui::GetCursorScreenPos();

        ImVec2 header_min = cursor_screen;
        ImVec2 header_max = ImVec2(cursor_screen.x + actual_size.x, cursor_screen.y + header_height);
        draw_list->AddRectFilled(header_min, header_max, col_child_top_bar);

        ImVec2 accent_min = ImVec2(header_min.x, header_min.y);
        ImVec2 accent_max = ImVec2(header_min.x + accent_width, header_max.y);
        draw_list->AddRectFilled(accent_min, accent_max, col_accent_rect);

        ImVec2 text_pos = ImVec2(header_min.x + accent_width + header_text_pad_x, header_min.y + (header_height - ImGui::GetTextLineHeight()) * 0.5f);
        draw_list->AddText(text_pos, col_header_text, label);

        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
        ImGui::Dummy(ImVec2(actual_size.x, header_height));
        ImGui::PopStyleVar();

        float content_height = actual_size.y - header_height;
        if (content_height < 1.0f)
            content_height = 1.0f;

        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::ColorConvertU32ToFloat4(col_child_bg));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.153f, 0.149f, 0.169f, 0.5f));
        ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImGui::ColorConvertU32ToFloat4(col_scrollbar_bg));
        ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImGui::ColorConvertU32ToFloat4(col_scrollbar_grab));
        ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImGui::ColorConvertU32ToFloat4(col_scrollbar_hover));
        ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, ImGui::ColorConvertU32ToFloat4(col_scrollbar_active));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 6.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 4.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 2.0f);

        std::string child_id = std::string("##child_content_") + label;

        bool visible = ImGui::BeginChild(
            child_id.c_str(),
            ImVec2(actual_size.x, content_height),
            ImGuiChildFlags_Borders,
            ImGuiWindowFlags_None
        );

        return visible;
    }

    void end_child()
    {
        ImGui::EndChild();
        ImGui::PopStyleVar(5);
        ImGui::PopStyleColor(6);
        ImGui::EndGroup();
    }

    bool button(const char* label, const ImVec2& size)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        const ImVec2 pos = window->DC.CursorPos;
        const ImVec2 button_size(
            size.x > 0.0f ? size.x : label_size.x + 16.0f,
            size.y > 0.0f ? size.y : 22.0f
        );
        const ImRect bb(pos, pos + button_size);

        ImGui::ItemSize(bb, g.Style.FramePadding.y);
        if (!ImGui::ItemAdd(bb, id))
            return false;

        bool hovered = false;
        bool held = false;
        const bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        ImGuiStorage* storage = ImGui::GetStateStorage();
        const ImGuiID hover_anim_id = window->GetID((const void*)(intptr_t)(id + 5000));
        float hover_anim = storage->GetFloat(hover_anim_id, hovered ? 1.0f : 0.0f);
        const float hover_target = hovered ? 1.0f : 0.0f;
        const float step = g.IO.DeltaTime * 10.0f;
        hover_anim = hover_anim < hover_target
            ? ImMin(hover_anim + step, hover_target)
            : ImMax(hover_anim - step, hover_target);
        storage->SetFloat(hover_anim_id, hover_anim);

        const ImU32 idle_bg = IM_COL32(0x22, 0x22, 0x24, 0xFF);
        const ImU32 hover_bg = IM_COL32(0x2A, 0x2A, 0x2D, 0xFF);
        const ImU32 background = held
            ? IM_COL32(0x30, 0x30, 0x34, 0xFF)
            : lerp_color(idle_bg, hover_bg, hover_anim);
        const ImU32 text_color = lerp_color(col_combo_muted, IM_COL32_WHITE, hover_anim);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        draw_list->AddRectFilled(bb.Min, bb.Max, background);
        draw_list->AddRect(
            bb.Min + ImVec2(0.5f, 0.5f), bb.Max - ImVec2(0.5f, 0.5f),
            hovered ? col_combo_accent : col_combo_border, 0.0f, 0, 1.0f
        );

        const ImVec2 text_pos(
            std::floor(bb.Min.x + (button_size.x - label_size.x) * 0.5f),
            std::floor(bb.Min.y + (button_size.y - label_size.y) * 0.5f)
        );
        draw_list->AddText(text_pos, text_color, label);
        return pressed;
    }

    void section_label(const char* label)
    {
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        const float width = ImGui::GetContentRegionAvail().x;
        const ImVec2 text_size = ImGui::CalcTextSize(label);
        const float height = ImGui::GetTextLineHeight();
        const float line_y = std::floor(pos.y + height * 0.5f) + 0.5f;
        const float text_x = pos.x + 15.0f;
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        draw_list->AddLine(ImVec2(pos.x, line_y), ImVec2(pos.x + 9.0f, line_y), col_combo_accent, 1.0f);
        draw_list->AddText(ImVec2(text_x, pos.y), col_header_text, label);
        const float right_line_x = text_x + text_size.x + 8.0f;
        if (right_line_x < pos.x + width)
        {
            draw_list->AddLine(
                ImVec2(right_line_x, line_y), ImVec2(pos.x + width, line_y),
                col_combo_border, 1.0f
            );
        }

        ImGui::Dummy(ImVec2(width, height));
    }

    bool checkbox_hotkey(const char* label, bool* v, int* key, bool* binding)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        float square_sz = 14.0f;
        float height = ImMax(square_sz, label_size.y) + style.FramePadding.y * 2.0f;
        
        ImVec2 pos = window->DC.CursorPos;
        float width = ImGui::GetContentRegionAvail().x;
        
        ImRect total_bb(pos, pos + ImVec2(width, height));
        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id))
            return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

        if (binding && key && *binding)
        {
            g.ActiveId = id;
            for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; k++)
            {
                if (k == ImGuiKey_MouseLeft)
                    continue;

                if (ImGui::IsKeyPressed((ImGuiKey)k))
                {
                    if (k == ImGuiKey_Escape)
                        *key = 0;
                    else
                        *key = k;
                    *binding = false;
                    break;
                }
            }

            if (ImGui::IsMouseClicked(0) && !hovered)
            {
                *binding = false;
            }
        }

        ImGuiStorage* storage = ImGui::GetStateStorage();
        ImGuiID anim_id = window->GetID((const void*)(intptr_t)(id + 2000));
        float anim = storage->GetFloat(anim_id, *v ? 1.0f : 0.0f);
        float target = *v ? 1.0f : 0.0f;
        float speed = 8.0f;
        if (anim != target)
        {
            float dt = g.IO.DeltaTime;
            if (anim < target)
                anim = ImMin(anim + dt * speed, target);
            else
                anim = ImMax(anim - dt * speed, target);
            storage->SetFloat(anim_id, anim);
        }

        ImGuiID hover_anim_id = window->GetID((const void*)(intptr_t)(id + 3000));
        float hover_anim = storage->GetFloat(hover_anim_id, hovered ? 1.0f : 0.0f);
        float hover_target = hovered ? 1.0f : 0.0f;
        if (hover_anim != hover_target)
        {
            float dt = g.IO.DeltaTime;
            if (hover_anim < hover_target)
                hover_anim = ImMin(hover_anim + dt * speed, hover_target);
            else
                hover_anim = ImMax(hover_anim - dt * speed, hover_target);
            storage->SetFloat(hover_anim_id, hover_anim);
        }

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImRect check_bb(pos + ImVec2(0.0f, (height - square_sz) * 0.5f), pos + ImVec2(square_sz, (height - square_sz) * 0.5f + square_sz));

        float border_thickness = 1.0f + anim;

        ImU32 unchecked_bg = IM_COL32(56, 55, 60, 255);
        ImU32 checked_bg = IM_COL32(186, 247, 254, 255);
        ImU32 bg_col = lerp_color(unchecked_bg, checked_bg, anim);

        ImU32 unchecked_border = lerp_color(IM_COL32(62, 62, 65, 255), IM_COL32(186, 247, 254, 255), hover_anim);
        ImU32 checked_border = IM_COL32(186, 247, 254, 255);
        ImU32 border_col = lerp_color(unchecked_border, checked_border, anim);

        float inset = anim * 0.5f;
        ImVec2 anim_min = check_bb.Min + ImVec2(inset, inset);
        ImVec2 anim_max = check_bb.Max - ImVec2(inset, inset);

        draw_list->AddRectFilled(anim_min, anim_max, bg_col);

        if (anim > 0.0f)
        {
            draw_list->AddRect(anim_min - ImVec2(1.0f, 1.0f), anim_max + ImVec2(1.0f, 1.0f), IM_COL32(186, 247, 254, (int)(anim * 40.0f)), 0.0f, 0, 1.0f);
            draw_list->AddRect(anim_min - ImVec2(2.0f, 2.0f), anim_max + ImVec2(2.0f, 2.0f), IM_COL32(186, 247, 254, (int)(anim * 20.0f)), 0.0f, 0, 1.0f);
        }

        draw_list->AddRect(anim_min, anim_max, border_col, 0.0f, 0, border_thickness);

        ImVec2 text_pos(check_bb.Max.x + style.ItemInnerSpacing.x, pos.y + (height - ImGui::GetTextLineHeight()) * 0.5f);
        ImU32 unchecked_text = lerp_color(IM_COL32(111, 111, 115, 255), IM_COL32(200, 200, 200, 255), hover_anim);
        ImU32 checked_text = IM_COL32(255, 255, 255, 255);
        ImU32 text_col = lerp_color(unchecked_text, checked_text, anim);
        
        ImGui::PushStyleColor(ImGuiCol_Text, text_col);
        ImGui::RenderText(text_pos, label);
        ImGui::PopStyleColor();

        if (key && binding)
        {
            char hotkey_buf[64];
            ImU32 hotkey_col = IM_COL32(64, 64, 64, 255);

            if (*binding)
            {
                strcpy_s(hotkey_buf, "[ waiting... ]");
                hotkey_col = IM_COL32(64, 64, 64, 255);
            }
            else if (*key == 0)
            {
                strcpy_s(hotkey_buf, "[-]");
                hotkey_col = IM_COL32(64, 64, 64, 255);
            }
            else
            {
                sprintf_s(hotkey_buf, "[ %s ]", get_key_name(*key));
                hotkey_col = IM_COL32(64, 64, 64, 255);
            }

            ImVec2 hotkey_sz = ImGui::CalcTextSize(hotkey_buf);
            float right_margin = 4.0f;
            ImVec2 hotkey_pos = ImVec2(pos.x + width - hotkey_sz.x - right_margin, pos.y + (height - hotkey_sz.y) * 0.5f);
            draw_list->AddText(hotkey_pos, hotkey_col, hotkey_buf);

            ImRect hotkey_bb(ImVec2(pos.x + width - hotkey_sz.x - 10.0f, pos.y), ImVec2(pos.x + width, pos.y + height));

            if (pressed)
            {
                ImVec2 mouse_pos = ImGui::GetIO().MousePos;
                if (mouse_pos.x >= hotkey_bb.Min.x && mouse_pos.x <= hotkey_bb.Max.x &&
                    mouse_pos.y >= hotkey_bb.Min.y && mouse_pos.y <= hotkey_bb.Max.y)
                {
                    *binding = !*binding;
                }
                else
                {
                    *v = !*v;
                    ImGui::MarkItemEdited(id);
                }
            }
        }
        else
        {
            if (pressed)
            {
                *v = !*v;
                ImGui::MarkItemEdited(id);
            }
        }

        return pressed;
    }

    bool checkbox_color(const char* label, bool* v, float* col_array)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        float square_sz = 14.0f;
        float height = ImMax(square_sz, label_size.y) + style.FramePadding.y * 2.0f;
        
        ImVec2 pos = window->DC.CursorPos;
        float width = ImGui::GetContentRegionAvail().x;
        
        ImRect total_bb(pos, pos + ImVec2(width, height));
        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id))
            return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

        ImGuiStorage* storage = ImGui::GetStateStorage();
        ImGuiID anim_id = window->GetID((const void*)(intptr_t)(id + 2000));
        float anim = storage->GetFloat(anim_id, *v ? 1.0f : 0.0f);
        float target = *v ? 1.0f : 0.0f;
        float speed = 8.0f;
        if (anim != target)
        {
            float dt = g.IO.DeltaTime;
            if (anim < target)
                anim = ImMin(anim + dt * speed, target);
            else
                anim = ImMax(anim - dt * speed, target);
            storage->SetFloat(anim_id, anim);
        }

        ImGuiID hover_anim_id = window->GetID((const void*)(intptr_t)(id + 3000));
        float hover_anim = storage->GetFloat(hover_anim_id, hovered ? 1.0f : 0.0f);
        float hover_target = hovered ? 1.0f : 0.0f;
        if (hover_anim != hover_target)
        {
            float dt = g.IO.DeltaTime;
            if (hover_anim < hover_target)
                hover_anim = ImMin(hover_anim + dt * speed, hover_target);
            else
                hover_anim = ImMax(hover_anim - dt * speed, hover_target);
            storage->SetFloat(hover_anim_id, hover_anim);
        }

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImRect check_bb(pos + ImVec2(0.0f, (height - square_sz) * 0.5f), pos + ImVec2(square_sz, (height - square_sz) * 0.5f + square_sz));

        float border_thickness = 1.0f + anim;

        ImU32 unchecked_bg = IM_COL32(56, 55, 60, 255);
        ImU32 checked_bg = IM_COL32(186, 247, 254, 255);
        ImU32 bg_col = lerp_color(unchecked_bg, checked_bg, anim);

        ImU32 unchecked_border = lerp_color(IM_COL32(62, 62, 65, 255), IM_COL32(186, 247, 254, 255), hover_anim);
        ImU32 checked_border = IM_COL32(186, 247, 254, 255);
        ImU32 border_col = lerp_color(unchecked_border, checked_border, anim);

        float inset = anim * 0.5f;
        ImVec2 anim_min = check_bb.Min + ImVec2(inset, inset);
        ImVec2 anim_max = check_bb.Max - ImVec2(inset, inset);

        draw_list->AddRectFilled(anim_min, anim_max, bg_col);

        if (anim > 0.0f)
        {
            draw_list->AddRect(anim_min - ImVec2(1.0f, 1.0f), anim_max + ImVec2(1.0f, 1.0f), IM_COL32(186, 247, 254, (int)(anim * 40.0f)), 0.0f, 0, 1.0f);
            draw_list->AddRect(anim_min - ImVec2(2.0f, 2.0f), anim_max + ImVec2(2.0f, 2.0f), IM_COL32(186, 247, 254, (int)(anim * 20.0f)), 0.0f, 0, 1.0f);
        }

        draw_list->AddRect(anim_min, anim_max, border_col, 0.0f, 0, border_thickness);

        ImVec2 text_pos(check_bb.Max.x + style.ItemInnerSpacing.x, pos.y + (height - ImGui::GetTextLineHeight()) * 0.5f);
        ImU32 unchecked_text = lerp_color(IM_COL32(111, 111, 115, 255), IM_COL32(200, 200, 200, 255), hover_anim);
        ImU32 checked_text = IM_COL32(255, 255, 255, 255);
        ImU32 text_col = lerp_color(unchecked_text, checked_text, anim);
        
        ImGui::PushStyleColor(ImGuiCol_Text, text_col);
        ImGui::RenderText(text_pos, label);
        ImGui::PopStyleColor();

        float cb_w = 24.0f;
        float cb_h = 12.0f;
        float right_margin = 4.0f;
        ImVec2 cb_min(pos.x + width - cb_w - right_margin, pos.y + (height - cb_h) * 0.5f);
        ImVec2 cb_max(pos.x + width - right_margin, pos.y + (height - cb_h) * 0.5f + cb_h);

        ImU32 col_packed = ImGui::ColorConvertFloat4ToU32(*(ImVec4*)col_array);
        draw_list->AddRectFilled(cb_min, cb_max, col_packed);
        draw_list->AddRect(cb_min, cb_max, Color(0x242426).pack(), 0.0f, 0, 1.0f);

        ImRect color_bb(ImVec2(pos.x + width - cb_w - 8.0f, pos.y), ImVec2(pos.x + width, pos.y + height));
        bool color_box_clicked = false;

        if (pressed)
        {
            ImVec2 mouse_pos = ImGui::GetIO().MousePos;
            if (mouse_pos.x >= color_bb.Min.x && mouse_pos.x <= color_bb.Max.x &&
                mouse_pos.y >= color_bb.Min.y && mouse_pos.y <= color_bb.Max.y)
            {
                color_box_clicked = true;
            }
            else
            {
                *v = !*v;
                ImGui::MarkItemEdited(id);
            }        }

        std::string popup_id = std::string("##color_popup_") + label;
        if (color_box_clicked)
        {
            ImGui::OpenPopup(popup_id.c_str());
        }

        if (ImGui::BeginPopup(popup_id.c_str()))
        {
            ImGui::ColorPicker4("##picker", col_array, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::EndPopup();
        }

        return pressed;
    }

    bool checkbox_double_color(const char* label, bool* v, float* col_array1, float* col_array2)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);

        ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        float square_sz = 14.0f;
        float height = ImMax(square_sz, label_size.y) + style.FramePadding.y * 2.0f;
        
        ImVec2 pos = window->DC.CursorPos;
        float width = ImGui::GetContentRegionAvail().x;
        
        ImRect total_bb(pos, pos + ImVec2(width, height));
        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id))
            return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

        ImGuiStorage* storage = ImGui::GetStateStorage();
        ImGuiID anim_id = window->GetID((const void*)(intptr_t)(id + 2000));
        float anim = storage->GetFloat(anim_id, *v ? 1.0f : 0.0f);
        float target = *v ? 1.0f : 0.0f;
        float speed = 8.0f;
        if (anim != target)
        {
            float dt = g.IO.DeltaTime;
            if (anim < target)
                anim = ImMin(anim + dt * speed, target);
            else
                anim = ImMax(anim - dt * speed, target);
            storage->SetFloat(anim_id, anim);
        }

        ImGuiID hover_anim_id = window->GetID((const void*)(intptr_t)(id + 3000));
        float hover_anim = storage->GetFloat(hover_anim_id, hovered ? 1.0f : 0.0f);
        float hover_target = hovered ? 1.0f : 0.0f;
        if (hover_anim != hover_target)
        {
            float dt = g.IO.DeltaTime;
            if (hover_anim < hover_target)
                hover_anim = ImMin(hover_anim + dt * speed, hover_target);
            else
                hover_anim = ImMax(hover_anim - dt * speed, hover_target);
            storage->SetFloat(hover_anim_id, hover_anim);
        }

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImRect check_bb(pos + ImVec2(0.0f, (height - square_sz) * 0.5f), pos + ImVec2(square_sz, (height - square_sz) * 0.5f + square_sz));

        float border_thickness = 1.0f + anim;

        ImU32 unchecked_bg = IM_COL32(56, 55, 60, 255);
        ImU32 checked_bg = IM_COL32(186, 247, 254, 255);
        ImU32 bg_col = lerp_color(unchecked_bg, checked_bg, anim);

        ImU32 unchecked_border = lerp_color(IM_COL32(62, 62, 65, 255), IM_COL32(186, 247, 254, 255), hover_anim);
        ImU32 checked_border = IM_COL32(186, 247, 254, 255);
        ImU32 border_col = lerp_color(unchecked_border, checked_border, anim);

        float inset = anim * 0.5f;
        ImVec2 anim_min = check_bb.Min + ImVec2(inset, inset);
        ImVec2 anim_max = check_bb.Max - ImVec2(inset, inset);

        draw_list->AddRectFilled(anim_min, anim_max, bg_col);

        if (anim > 0.0f)
        {
            draw_list->AddRect(anim_min - ImVec2(1.0f, 1.0f), anim_max + ImVec2(1.0f, 1.0f), IM_COL32(186, 247, 254, (int)(anim * 40.0f)), 0.0f, 0, 1.0f);
            draw_list->AddRect(anim_min - ImVec2(2.0f, 2.0f), anim_max + ImVec2(2.0f, 2.0f), IM_COL32(186, 247, 254, (int)(anim * 20.0f)), 0.0f, 0, 1.0f);
        }

        draw_list->AddRect(anim_min, anim_max, border_col, 0.0f, 0, border_thickness);

        ImVec2 text_pos(check_bb.Max.x + style.ItemInnerSpacing.x, pos.y + (height - ImGui::GetTextLineHeight()) * 0.5f);
        ImU32 unchecked_text = lerp_color(IM_COL32(111, 111, 115, 255), IM_COL32(200, 200, 200, 255), hover_anim);
        ImU32 checked_text = IM_COL32(255, 255, 255, 255);
        ImU32 text_col = lerp_color(unchecked_text, checked_text, anim);
        
        ImGui::PushStyleColor(ImGuiCol_Text, text_col);
        ImGui::RenderText(text_pos, label);
        ImGui::PopStyleColor();

        float cb_w = 24.0f;
        float cb_h = 12.0f;
        float right_margin = 4.0f;
        float gap = 6.0f;

        ImVec2 cb2_min(pos.x + width - cb_w - right_margin, pos.y + (height - cb_h) * 0.5f);
        ImVec2 cb2_max(pos.x + width - right_margin, pos.y + (height - cb_h) * 0.5f + cb_h);

        ImVec2 cb1_min(pos.x + width - 2.0f * cb_w - gap - right_margin, pos.y + (height - cb_h) * 0.5f);
        ImVec2 cb1_max(pos.x + width - cb_w - gap - right_margin, pos.y + (height - cb_h) * 0.5f + cb_h);

        ImU32 col_packed1 = ImGui::ColorConvertFloat4ToU32(*(ImVec4*)col_array1);
        draw_list->AddRectFilled(cb1_min, cb1_max, col_packed1);
        draw_list->AddRect(cb1_min, cb1_max, Color(0x242426).pack(), 0.0f, 0, 1.0f);

        ImU32 col_packed2 = ImGui::ColorConvertFloat4ToU32(*(ImVec4*)col_array2);
        draw_list->AddRectFilled(cb2_min, cb2_max, col_packed2);
        draw_list->AddRect(cb2_min, cb2_max, Color(0x242426).pack(), 0.0f, 0, 1.0f);

        ImRect color_bb1(ImVec2(cb1_min.x - 4.0f, pos.y), ImVec2(cb1_max.x + 3.0f, pos.y + height));
        ImRect color_bb2(ImVec2(cb2_min.x - 3.0f, pos.y), ImVec2(pos.x + width, pos.y + height));

        bool color_box_clicked1 = false;
        bool color_box_clicked2 = false;

        if (pressed)
        {
            ImVec2 mouse_pos = ImGui::GetIO().MousePos;
            if (mouse_pos.x >= color_bb1.Min.x && mouse_pos.x <= color_bb1.Max.x &&
                mouse_pos.y >= color_bb1.Min.y && mouse_pos.y <= color_bb1.Max.y)
            {
                color_box_clicked1 = true;
            }
            else if (mouse_pos.x >= color_bb2.Min.x && mouse_pos.x <= color_bb2.Max.x &&
                     mouse_pos.y >= color_bb2.Min.y && mouse_pos.y <= color_bb2.Max.y)
            {
                color_box_clicked2 = true;
            }
            else
            {
                *v = !*v;
                ImGui::MarkItemEdited(id);
            }
        }

        std::string popup_id1 = std::string("##color_popup1_") + label;
        std::string popup_id2 = std::string("##color_popup2_") + label;

        if (color_box_clicked1)
        {
            ImGui::OpenPopup(popup_id1.c_str());
        }
        else if (color_box_clicked2)
        {
            ImGui::OpenPopup(popup_id2.c_str());
        }

        if (ImGui::BeginPopup(popup_id1.c_str()))
        {
            ImGui::ColorPicker4("##picker1", col_array1, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopup(popup_id2.c_str()))
        {
            ImGui::ColorPicker4("##picker2", col_array2, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::EndPopup();
        }

        return pressed;
    }

    static void draw_combo_arrow(ImDrawList* draw_list, ImVec2 center, float size, ImU32 color, float open_amount)
    {
        float half_w = size * 0.55f;
        float half_h = size * 0.4f;
        const float arm_y = center.y - half_h * (1.0f - open_amount);
        const float tip_y = center.y + half_h * (1.0f - open_amount);
        ImVec2 p_left(center.x - half_w, arm_y);
        ImVec2 p_right(center.x + half_w, arm_y);
        ImVec2 p_tip(center.x, tip_y);
        draw_list->AddLine(p_left, p_tip, color, 1.5f);
        draw_list->AddLine(p_right, p_tip, color, 1.5f);
    }

    static void draw_combo_item_text(ImDrawList* draw_list, const ImVec2& item_min,
        const ImVec2& item_max, const char* text, ImU32 color)
    {
        const ImVec2 text_size = ImGui::CalcTextSize(text);
        const ImVec2 text_pos(
            item_min.x + 9.0f,
            std::floor(item_min.y + (item_max.y - item_min.y - text_size.y) * 0.5f)
        );
        draw_list->AddText(text_pos, color, text);
    }

    static bool draw_combo_frame(const char* str_id, const char* preview_text, float& out_width, float combo_h, ImVec2& out_pos)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(str_id);
        out_width = ImGui::GetContentRegionAvail().x;
        out_pos   = window->DC.CursorPos;

        ImRect total_bb(out_pos, out_pos + ImVec2(out_width, combo_h));
        ImGui::ItemSize(total_bb, g.Style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id))
            return false;

        bool hovered = ImGui::IsItemHovered();
        bool pressed = ImGui::IsItemClicked(0);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        ImGuiStorage* storage = ImGui::GetStateStorage();
        ImGuiID hover_anim_id = window->GetID((const void*)(intptr_t)(id + 3000));
        float hover_anim = storage->GetFloat(hover_anim_id, hovered ? 1.0f : 0.0f);
        float hover_target = hovered ? 1.0f : 0.0f;
        float hover_speed = 8.0f;
        if (hover_anim != hover_target)
        {
            hover_anim = hover_anim < hover_target
                ? ImMin(hover_anim + g.IO.DeltaTime * hover_speed, hover_target)
                : ImMax(hover_anim - g.IO.DeltaTime * hover_speed, hover_target);
            storage->SetFloat(hover_anim_id, hover_anim);
        }

        ImU32 bg_col     = col_combo_bg;
        ImU32 border_col = lerp_color(col_combo_border, col_combo_accent, hover_anim);
        ImU32 accent_col = col_combo_accent;
        ImU32 arrow_col  = lerp_color(col_combo_muted, col_combo_accent, hover_anim);

        ImVec2 frame_min = out_pos;
        ImVec2 frame_max = out_pos + ImVec2(out_width, combo_h);

        draw_list->AddRectFilled(frame_min, frame_max, bg_col);

        bool popup_open = ImGui::IsPopupOpen(str_id);
        const ImGuiID arrow_anim_id = window->GetID((const void*)(intptr_t)(id + 4000));
        float arrow_anim = storage->GetFloat(arrow_anim_id, popup_open ? 1.0f : 0.0f);
        const float arrow_target = popup_open ? 1.0f : 0.0f;
        const float arrow_step = g.IO.DeltaTime * 8.0f;
        arrow_anim = arrow_anim < arrow_target
            ? ImMin(arrow_anim + arrow_step, arrow_target)
            : ImMax(arrow_anim - arrow_step, arrow_target);
        storage->SetFloat(arrow_anim_id, arrow_anim);

        if (popup_open)
        {
            
            draw_list->AddLine(ImVec2(frame_min.x, frame_min.y + 0.75f), ImVec2(frame_max.x, frame_min.y + 0.75f), border_col, 1.5f);
            
            draw_list->AddLine(ImVec2(frame_min.x + 0.75f, frame_min.y), ImVec2(frame_min.x + 0.75f, frame_max.y), border_col, 1.5f);
            
            draw_list->AddLine(ImVec2(frame_max.x - 0.75f, frame_min.y), ImVec2(frame_max.x - 0.75f, frame_max.y), border_col, 1.5f);
        }
        else
        {
            
            draw_list->AddRect(frame_min + ImVec2(0.75f, 0.75f), frame_max - ImVec2(0.75f, 0.75f), border_col, 0.0f, 0, 1.5f);
        }
        draw_list->AddRectFilled(frame_min, ImVec2(frame_min.x + 1.5f, frame_max.y), accent_col);

        float arrow_area = combo_h;
        float arrow_size = 7.0f;
        ImVec2 arrow_center(frame_max.x - arrow_area * 0.5f, frame_min.y + combo_h * 0.5f);
        draw_combo_arrow(draw_list, arrow_center, arrow_size, arrow_col, arrow_anim);

        float text_x = frame_min.x + 9.0f;
        float text_y = frame_min.y + (combo_h - ImGui::GetTextLineHeight()) * 0.5f;
        draw_list->AddText(ImVec2(text_x, text_y), IM_COL32(200, 200, 205, 255), preview_text);

        if (pressed)
            ImGui::OpenPopup(str_id);

        return true;
    }

    static void begin_combo_popup(const char* str_id, float frame_x, float frame_y, float frame_w, float combo_h)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        ImGuiContext& g = *GImGui;
        ImGuiID id = window->GetID(str_id);
        ImGuiStorage* storage = ImGui::GetStateStorage();

        bool is_open = ImGui::IsPopupOpen(str_id);
        ImGuiID anim_id = window->GetID((const void*)(intptr_t)(id + 5000));
        float anim = storage->GetFloat(anim_id, 0.0f);
        float target = is_open ? 1.0f : 0.0f;
        float speed = 10.0f;

        if (anim != target)
        {
            anim = anim < target
                ? ImMin(anim + g.IO.DeltaTime * speed, target)
                : ImMax(anim - g.IO.DeltaTime * speed, target);
            storage->SetFloat(anim_id, anim);
        }

        ImGui::SetNextWindowPos(ImVec2(frame_x, frame_y + combo_h), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(frame_w, 0.0f), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_PopupBg,        col_combo_popup_bg);
        ImGui::PushStyleColor(ImGuiCol_Border,         col_combo_border);
        ImGui::PushStyleColor(ImGuiCol_Header,         IM_COL32(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered,  IM_COL32(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_HeaderActive,   IM_COL32(0, 0, 0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding,  0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha,         g.Style.Alpha * anim);
    }

    static void end_combo_popup()
    {
        ImGui::PopStyleVar(5);
        ImGui::PopStyleColor(5);
    }

    static void draw_selectable_accent(ImDrawList* draw_list, ImVec2 item_min, ImVec2 item_max)
    {
        draw_list->AddRectFilled(item_min, ImVec2(item_min.x + 1.5f, item_max.y), col_combo_accent);
    }

    static void draw_combo_selectable_palette(ImDrawList* draw_list, const ImVec2& item_min,
        const ImVec2& item_max, const char* text, bool selected, bool hovered)
    {
        if (selected)
            draw_list->AddRectFilled(item_min, item_max, col_combo_selected);
        else if (hovered)
            draw_list->AddRectFilled(item_min, item_max, col_combo_hover);

        const ImU32 text_color = selected
            ? IM_COL32(255, 255, 255, 255)
            : col_combo_muted;
        draw_combo_item_text(draw_list, item_min, item_max, text, text_color);
    }

    bool combo_single(const char* label, int* current_item, const char* const* items, int item_count)
    {
        const float combo_h = 22.0f;
        const char* preview = ((*current_item >= 0) && (*current_item < item_count)) ? items[*current_item] : "";
        float width = 0.0f;
        ImVec2 pos;

        draw_combo_frame(label, preview, width, combo_h, pos);

        begin_combo_popup(label, pos.x, pos.y, width, combo_h);

        bool value_changed = false;
        if (ImGui::BeginPopup(label))
        {
            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            for (int i = 0; i < item_count; i++)
            {
                bool is_selected = (*current_item == i);
                ImVec2 item_min  = ImGui::GetCursorScreenPos();
                ImVec2 item_max  = item_min + ImVec2(width, combo_h);

                ImGui::PushID(i);
                if (ImGui::Selectable(("##item_" + std::to_string(i)).c_str(), is_selected,
                    ImGuiSelectableFlags_None, ImVec2(0.0f, combo_h)))
                {
                    *current_item  = i;
                    value_changed  = true;
                    ImGui::CloseCurrentPopup();
                }

                item_min = ImGui::GetItemRectMin();
                item_max = ImGui::GetItemRectMax();
                draw_combo_selectable_palette(
                    draw_list, item_min, item_max, items[i], is_selected, ImGui::IsItemHovered()
                );

                ImGui::PopID();
            }

            ImVec2 popup_min = ImGui::GetWindowPos();
            ImVec2 popup_max = popup_min + ImGui::GetWindowSize();
            ImU32 border_col = col_combo_border;
            
            
            draw_list->AddLine(ImVec2(popup_min.x + 0.75f, popup_min.y), ImVec2(popup_min.x + 0.75f, popup_max.y), border_col, 1.5f);
            
            draw_list->AddLine(ImVec2(popup_max.x - 0.75f, popup_min.y), ImVec2(popup_max.x - 0.75f, popup_max.y), border_col, 1.5f);
            
            draw_list->AddLine(ImVec2(popup_min.x, popup_max.y - 0.75f), ImVec2(popup_max.x, popup_max.y - 0.75f), border_col, 1.5f);

            
            for (int i = 0; i < item_count; i++)
            {
                bool is_selected = (*current_item == i);
                if (is_selected)
                {
                    ImVec2 item_min = popup_min + ImVec2(0.0f, i * combo_h);
                    ImVec2 item_max = item_min + ImVec2(width, combo_h);
                    draw_selectable_accent(draw_list, item_min, item_max);
                }
            }

            ImGui::EndPopup();
        }

        end_combo_popup();
        return value_changed;
    }

    bool combo_multi(const char* label, bool* selected, const char* const* items, int item_count)
    {
        const float combo_h = 22.0f;

        std::string preview;
        for (int i = 0; i < item_count; i++)
        {
            if (selected[i])
            {
                if (!preview.empty()) preview += ", ";
                preview += items[i];
            }
        }
        if (preview.empty()) preview = "None";

        float width = 0.0f;
        ImVec2 pos;
        draw_combo_frame(label, preview.c_str(), width, combo_h, pos);

        begin_combo_popup(label, pos.x, pos.y, width, combo_h);

        bool value_changed = false;
        if (ImGui::BeginPopup(label))
        {
            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            for (int i = 0; i < item_count; i++)
            {
                ImVec2 item_min = ImGui::GetCursorScreenPos();
                ImVec2 item_max = item_min + ImVec2(width, combo_h);

                ImGui::PushID(i);
                if (ImGui::Selectable(("##item_" + std::to_string(i)).c_str(), selected[i],
                    ImGuiSelectableFlags_DontClosePopups, ImVec2(0.0f, combo_h)))
                {
                    selected[i]   = !selected[i];
                    value_changed = true;
                }

                item_min = ImGui::GetItemRectMin();
                item_max = ImGui::GetItemRectMax();
                draw_combo_selectable_palette(
                    draw_list, item_min, item_max, items[i], selected[i], ImGui::IsItemHovered()
                );

                ImGui::PopID();
            }

            ImVec2 popup_min = ImGui::GetWindowPos();
            ImVec2 popup_max = popup_min + ImGui::GetWindowSize();
            ImU32 border_col = col_combo_border;
            
            
            draw_list->AddLine(ImVec2(popup_min.x + 0.75f, popup_min.y), ImVec2(popup_min.x + 0.75f, popup_max.y), border_col, 1.5f);
            
            draw_list->AddLine(ImVec2(popup_max.x - 0.75f, popup_min.y), ImVec2(popup_max.x - 0.75f, popup_max.y), border_col, 1.5f);
            
            draw_list->AddLine(ImVec2(popup_min.x, popup_max.y - 0.75f), ImVec2(popup_max.x, popup_max.y - 0.75f), border_col, 1.5f);

            
            for (int i = 0; i < item_count; i++)
            {
                if (selected[i])
                {
                    ImVec2 item_min = popup_min + ImVec2(0.0f, i * combo_h);
                    ImVec2 item_max = item_min + ImVec2(width, combo_h);
                    draw_selectable_accent(draw_list, item_min, item_max);
                }
            }

            ImGui::EndPopup();
        }

        end_combo_popup();
        return value_changed;
    }

    template <typename T>
    static bool slider_scalar(const char* label, ImGuiDataType data_type, T* value,
        T min_value, T max_value, const char* format)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(label);
        const ImVec2 pos = window->DC.CursorPos;
        const ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        const float width = ImGui::GetContentRegionAvail().x;
        const float track_height = 14.0f;
        const float label_spacing = 2.0f;

        const ImRect label_bb(pos, pos + ImVec2(width, label_size.y));
        const ImRect track_bb(
            ImVec2(pos.x, label_bb.Max.y + label_spacing),
            ImVec2(pos.x + width, label_bb.Max.y + label_spacing + track_height)
        );
        const ImRect total_bb(pos, track_bb.Max);

        ImGui::ItemSize(total_bb, g.Style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id, &track_bb))
            return false;

        const bool hovered = ImGui::ItemHoverable(track_bb, id, g.LastItemData.ItemFlags);
        const bool clicked = hovered && ImGui::IsMouseClicked(0, ImGuiInputFlags_None, id);
        const bool make_active = clicked || g.NavActivateId == id;
        if (make_active && clicked)
            ImGui::SetKeyOwner(ImGuiKey_MouseLeft, id);
        if (make_active)
        {
            ImGui::SetActiveID(id, window);
            ImGui::SetFocusID(id, window);
            ImGui::FocusWindow(window);
            g.ActiveIdUsingNavDirMask |= (1 << ImGuiDir_Left) | (1 << ImGuiDir_Right);
        }

        ImGuiStorage* storage = ImGui::GetStateStorage();
        ImGuiID hover_anim_id = window->GetID((const void*)(intptr_t)(id + 3000));
        float hover_anim = storage->GetFloat(hover_anim_id, hovered ? 1.0f : 0.0f);
        float hover_target = hovered ? 1.0f : 0.0f;
        float hover_speed = 8.0f;
        if (hover_anim != hover_target)
        {
            hover_anim = hover_anim < hover_target
                ? ImMin(hover_anim + g.IO.DeltaTime * hover_speed, hover_target)
                : ImMax(hover_anim - g.IO.DeltaTime * hover_speed, hover_target);
            storage->SetFloat(hover_anim_id, hover_anim);
        }

        ImRect grab_bb;
        const bool value_changed = ImGui::SliderBehavior(
            track_bb, id, data_type, value, &min_value, &max_value, format,
            ImGuiSliderFlags_AlwaysClamp, &grab_bb
        );
        if (value_changed)
            ImGui::MarkItemEdited(id);

        const double range = static_cast<double>(max_value) - static_cast<double>(min_value);
        const float fill_ratio = range > 0.0
            ? ImSaturate(static_cast<float>((static_cast<double>(*value) - static_cast<double>(min_value)) / range))
            : 0.0f;

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        const ImVec2 inner_min = track_bb.Min + ImVec2(1.0f, 1.0f);
        const ImVec2 inner_max = track_bb.Max - ImVec2(1.0f, 1.0f);
        draw_list->AddRectFilled(inner_min, inner_max, Color(0x222224).pack());
        if (fill_ratio > 0.0f)
        {
            const float fill_x = inner_min.x + (inner_max.x - inner_min.x) * fill_ratio;
            draw_list->AddRectFilled(inner_min, ImVec2(fill_x, inner_max.y), Color(0xAEE4EB).pack());
        }

        ImU32 border_col = lerp_color(Color(0x272727).pack(), Color(0xAEE4EB).pack(), hover_anim);
        draw_list->AddRect(
            track_bb.Min + ImVec2(0.5f, 0.5f),
            track_bb.Max - ImVec2(0.5f, 0.5f),
            border_col, 0.0f, 0, 1.0f
        );

        char value_buffer[64];
        ImGui::DataTypeFormatString(value_buffer, IM_COUNTOF(value_buffer), data_type, value, format);
        const ImVec2 value_size = ImGui::CalcTextSize(value_buffer);
        const ImU32 text_color = lerp_color(IM_COL32(111, 111, 115, 255), IM_COL32(200, 200, 205, 255), hover_anim);
        draw_list->AddText(label_bb.Min, text_color, label);
        draw_list->AddText(ImVec2(label_bb.Max.x - value_size.x, label_bb.Min.y), text_color, value_buffer);

        return value_changed;
    }

    bool slider_float(const char* label, float* value, float min_value, float max_value, const char* format)
    {
        return slider_scalar(label, ImGuiDataType_Float, value, min_value, max_value, format);
    }

    bool slider_int(const char* label, int* value, int min_value, int max_value, const char* format)
    {
        return slider_scalar(label, ImGuiDataType_S32, value, min_value, max_value, format);
    }

    static float ease_in(float t, int type)
    {
        switch (type)
        {
        case 1: return 1.0f - std::cos(t * IM_PI * 0.5f);
        case 2: return t * t;
        case 3: return t * t * t;
        case 4: return t * t * t * t;
        case 5: return t * t * t * t * t;
        case 6: return t <= 0.0f ? 0.0f : std::pow(2.0f, 10.0f * t - 10.0f);
        default: return t;
        }
    }

    static float evaluate_easing(float t, int type, int direction)
    {
        if (direction == 1)
            return 1.0f - ease_in(1.0f - t, type);
        if (direction == 2)
        {
            return t < 0.5f
                ? ease_in(t * 2.0f, type) * 0.5f
                : 1.0f - ease_in((1.0f - t) * 2.0f, type) * 0.5f;
        }
        return ease_in(t, type);
    }

    bool humanization(const char* label, int* easing_type, int* easing_direction,
        float* point_values, int point_count)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems || point_values == nullptr || point_count < 2)
            return false;

        ImGuiContext& g = *GImGui;
        const float width = ImGui::GetContentRegionAvail().x;
        const float header_height = 22.0f;
        const float graph_height = 76.0f;
        const float section_spacing = 4.0f;
        bool value_changed = false;

        ImGui::PushID(label);

        const ImVec2 header_min = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton("##humanization_header", ImVec2(width, header_height));
        const bool header_hovered = ImGui::IsItemHovered();
        ImGuiStorage* storage = ImGui::GetStateStorage();
        const ImGuiID open_id = ImGui::GetID("##humanization_open");
        bool open = storage->GetBool(open_id, true);
        if (ImGui::IsItemClicked())
        {
            open = !open;
            storage->SetBool(open_id, open);
        }

        const ImGuiID arrow_anim_id = ImGui::GetID("##humanization_arrow_anim");
        float arrow_anim = storage->GetFloat(arrow_anim_id, open ? 1.0f : 0.0f);
        const float arrow_target = open ? 1.0f : 0.0f;
        const float arrow_step = g.IO.DeltaTime * 8.0f;
        arrow_anim = arrow_anim < arrow_target
            ? ImMin(arrow_anim + arrow_step, arrow_target)
            : ImMax(arrow_anim - arrow_step, arrow_target);
        storage->SetFloat(arrow_anim_id, arrow_anim);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        const ImVec2 header_max = header_min + ImVec2(width, header_height);
        draw_list->AddRectFilled(header_min, header_max, col_combo_bg);
        draw_list->AddRect(
            header_min + ImVec2(0.5f, 0.5f), header_max - ImVec2(0.5f, 0.5f),
            col_combo_border, 0.0f, 0, 1.0f
        );
        draw_list->AddRectFilled(header_min, ImVec2(header_min.x + 1.5f, header_max.y), col_combo_accent);
        const float header_text_y = std::floor(header_min.y + (header_height - ImGui::GetTextLineHeight()) * 0.5f);
        draw_list->AddText(ImVec2(header_min.x + 9.0f, header_text_y), col_combo_muted, label);
        draw_combo_arrow(
            draw_list,
            ImVec2(header_max.x - header_height * 0.5f, header_min.y + header_height * 0.5f),
            7.0f,
            header_hovered ? col_combo_accent : col_combo_muted,
            arrow_anim
        );

        if (!open)
        {
            ImGui::PopID();
            return false;
        }

        ImGui::SetCursorScreenPos(ImVec2(header_min.x, header_max.y + section_spacing));
        const ImVec2 graph_min = ImGui::GetCursorScreenPos();
        const ImVec2 graph_max = graph_min + ImVec2(width, graph_height);
        ImGui::InvisibleButton(
            "##humanization_graph", ImVec2(width, graph_height), ImGuiButtonFlags_MouseButtonLeft
        );
        const bool graph_hovered = ImGui::IsItemHovered();
        if (graph_hovered)
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);

        draw_list->AddRectFilled(graph_min, graph_max, IM_COL32(0x12, 0x12, 0x14, 0xFF));
        draw_list->AddRect(
            graph_min + ImVec2(0.5f, 0.5f), graph_max - ImVec2(0.5f, 0.5f),
            col_combo_border, 0.0f, 0, 1.0f
        );

        const ImVec2 plot_min = graph_min + ImVec2(8.0f, 7.0f);
        const ImVec2 plot_max = graph_max - ImVec2(8.0f, 7.0f);

        if (ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Left))
        {
            const ImVec2 mouse = ImGui::GetIO().MousePos;
            const float x_ratio = ImSaturate((mouse.x - plot_min.x) / (plot_max.x - plot_min.x));
            const float y_value = 1.0f - ImSaturate((mouse.y - plot_min.y) / (plot_max.y - plot_min.y));
            const int point_index = ImClamp(
                static_cast<int>(std::round(x_ratio * static_cast<float>(point_count - 1))),
                0, point_count - 1
            );
            if (point_values[point_index] != y_value)
            {
                point_values[point_index] = y_value;
                value_changed = true;
            }
        }

        const ImU32 grid_color = IM_COL32(0x20, 0x20, 0x22, 0xFF);
        for (int i = 1; i < 6; ++i)
        {
            const float ratio = static_cast<float>(i) / 6.0f;
            const float x = ImLerp(plot_min.x, plot_max.x, ratio);
            const float y = ImLerp(plot_min.y, plot_max.y, ratio);
            draw_list->AddLine(ImVec2(x, plot_min.y), ImVec2(x, plot_max.y), grid_color);
            draw_list->AddLine(ImVec2(plot_min.x, y), ImVec2(plot_max.x, y), grid_color);
        }

        std::vector<ImVec2> points(point_count);
        for (int i = 0; i < point_count; ++i)
        {
            const float t = static_cast<float>(i) / static_cast<float>(point_count - 1);
            points[i] = ImVec2(
                ImLerp(plot_min.x, plot_max.x, t),
                ImLerp(plot_max.y, plot_min.y, ImSaturate(point_values[i]))
            );
        }

        for (int i = 0; i < point_count - 1; ++i)
        {
            const ImVec2 segment_fill[] = {
                points[i], points[i + 1],
                ImVec2(points[i + 1].x, plot_max.y), ImVec2(points[i].x, plot_max.y)
            };
            draw_list->AddConvexPolyFilled(segment_fill, IM_ARRAYSIZE(segment_fill), IM_COL32(0xAE, 0xE4, 0xEB, 0x12));
        }
        draw_list->AddPolyline(points.data(), point_count, col_combo_accent, ImDrawFlags_None, 1.5f);
        for (const ImVec2& point : points)
        {
            draw_list->AddCircleFilled(point, 3.5f, IM_COL32(0x2A, 0x2A, 0x2D, 0xFF), 12);
            draw_list->AddCircle(point, 3.5f, col_combo_accent, 12, 1.0f);
        }

        ImGui::SetCursorScreenPos(ImVec2(graph_min.x, graph_max.y + section_spacing));
        static const char* easing_types[] = { "Linear", "Sine", "Quad", "Cubic", "Quart", "Quint", "Expo" };
        static const char* easing_directions[] = { "In", "Out", "In Out" };
        const float combo_gap = 4.0f;
        const float combo_width = (width - combo_gap) * 0.5f;

        bool preset_changed = false;
        if (ImGui::BeginChild("##easing_type_slot", ImVec2(combo_width, 22.0f), ImGuiChildFlags_None,
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            preset_changed |= combo_single("##easing_type", easing_type, easing_types, IM_ARRAYSIZE(easing_types));
        }
        ImGui::EndChild();
        ImGui::SameLine(0.0f, combo_gap);
        if (ImGui::BeginChild("##easing_direction_slot", ImVec2(combo_width, 22.0f), ImGuiChildFlags_None,
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            preset_changed |= combo_single(
                "##easing_direction", easing_direction, easing_directions, IM_ARRAYSIZE(easing_directions)
            );
        }
        ImGui::EndChild();

        if (preset_changed)
        {
            for (int i = 0; i < point_count; ++i)
            {
                const float t = static_cast<float>(i) / static_cast<float>(point_count - 1);
                point_values[i] = evaluate_easing(t, *easing_type, *easing_direction);
            }
            value_changed = true;
        }

        ImGui::PopID();
        return value_changed;
    }

    bool begin_sub_group(bool enabled)
    {
        ImGuiContext& g = *GImGui;
        ImGuiWindow* window = g.CurrentWindow;
        ImGuiStorage* storage = ImGui::GetStateStorage();
        
        ImGuiID anim_id = window->GetID((const void*)(intptr_t)(g.LastItemData.ID + 1000));

        float anim = storage->GetFloat(anim_id, enabled ? 1.0f : 0.0f);
        float target = enabled ? 1.0f : 0.0f;
        float speed = 8.0f;
        
        if (anim != target)
        {
            float dt = g.IO.DeltaTime;
            if (anim < target)
                anim = ImMin(anim + dt * speed, target);
            else
                anim = ImMax(anim - dt * speed, target);
            storage->SetFloat(anim_id, anim);
        }

        if (anim <= 0.0f)
            return false;

        float line_x = ImGui::GetCursorScreenPos().x + 7.0f;
        float start_y = ImGui::GetCursorScreenPos().y;

        ImGui::Indent(20.0f);
        g_sub_groups.push_back({ start_y, line_x, anim });

        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, g.Style.Alpha * anim);

        return true;
    }

    void end_sub_group()
    {
        if (g_sub_groups.empty())
            return;

        SubGroupInfo info = g_sub_groups.back();
        g_sub_groups.pop_back();

        ImGui::PopStyleVar();

        ImGui::Unindent(20.0f);
        
        float end_y = ImGui::GetCursorScreenPos().y - ImGui::GetStyle().ItemSpacing.y;

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        
        ImU32 line_col = IM_COL32(186, 247, 254, (int)(info.anim * 255.0f));
        
        draw_list->AddLine(
            ImVec2(info.line_x, info.start_y),
            ImVec2(info.line_x, end_y),
            line_col,
            2.0f
        );
    }
}
