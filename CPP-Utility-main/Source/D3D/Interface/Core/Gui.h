#pragma once
#include "Global.h"

namespace app::ui::gui
{
    bool begin_child(const char* label, const ImVec2& size = ImVec2(0, 0));
    void end_child();
    bool button(const char* label, const ImVec2& size = ImVec2(0, 22.0f));
    void section_label(const char* label);

    bool checkbox_hotkey(const char* label, bool* v, int* key, bool* binding);
    bool checkbox_color(const char* label, bool* v, float* col_array);
    bool checkbox_double_color(const char* label, bool* v, float* col_array1, float* col_array2);
    bool combo_single(const char* label, int* current_item, const char* const* items, int item_count);
    bool combo_multi(const char* label, bool* selected, const char* const* items, int item_count);
    bool slider_float(const char* label, float* value, float min_value, float max_value, const char* format = "%.3f");
    bool slider_int(const char* label, int* value, int min_value, int max_value, const char* format = "%d");
    bool humanization(const char* label, int* easing_type, int* easing_direction,
        float* points, int point_count);
    bool begin_sub_group(bool enabled);
    void end_sub_group();
    ImU32 lerp_color(ImU32 col_a, ImU32 col_b, float t);

}
