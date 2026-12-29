#pragma once
#include "Global.h"

namespace app::ui
{
    class Window
    {
    public:
        static void draw();
        
    private:
        static void draw_header();
        static void draw_tab_contents();
    };
}
