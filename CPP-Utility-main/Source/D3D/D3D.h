#pragma once
#include "Global.h"

#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>

namespace app::d3d
{
    class Overlay
    {
    public:
        HWND m_hwnd{};
        WNDCLASSEXA m_window_class{};
        ID3D11Device* m_device{};
        ID3D11DeviceContext* m_device_context{};
        IDXGISwapChain* m_swap_chain{};
        ID3D11RenderTargetView* m_render_target{};

        bool m_running{};
        bool m_menu_open{ true };
        bool m_initialized{};
        bool m_show_crosshair{ true };

        float m_crosshair_size{ 8.0f };
        float m_crosshair_gap{ 4.0f };
        float m_crosshair_thickness{ 2.0f };
        float m_crosshair_color[4]{ 1.0f, 1.0f, 1.0f, 1.0f };

        int m_width{};
        int m_height{};
        int m_x{};
        int m_y{};

    public:
        static Overlay& get();

        bool create();
        void destroy();
        void run();
        void render();
        void resize();
        void toggle_menu();
        void set_click_through(bool enabled);

        bool is_running() const;
        bool is_menu_open() const;

    private:
        Overlay() = default;
        ~Overlay() = default;

        Overlay(const Overlay&) = delete;
        Overlay& operator=(const Overlay&) = delete;

        bool create_window_target();
        bool create_device();
        bool create_imgui();

        void destroy_imgui();
        void create_render_target();
        void destroy_render_target();

        void process_messages();
        void update_window_bounds();

        void begin_frame();
        void end_frame();

        void draw_menu();
        void draw_crosshair();
    };
}

namespace app::d3d
{
    bool create();
    void destroy();
    void run();
    void render();
    void toggle_menu();

    bool is_running();
    bool is_menu_open();
}

#define D3D app::d3d::Overlay::get()