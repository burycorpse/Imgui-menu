#include "Global.h"
#include "D3D.h"

#include <dwmapi.h>
#include "Interface/Core/Window.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dwmapi.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM w_param, LPARAM l_param);

namespace
{
    LRESULT CALLBACK overlay_window_proc(HWND hwnd, UINT msg, WPARAM w_param, LPARAM l_param)
    {
        if (D3D.is_menu_open() && ImGui_ImplWin32_WndProcHandler(hwnd, msg, w_param, l_param))
            return true;

        switch (msg)
        {
        case WM_SIZE:
            if (w_param != SIZE_MINIMIZED && D3D.m_device && D3D.m_swap_chain)
            {
                D3D.m_width = LOWORD(l_param);
                D3D.m_height = HIWORD(l_param);
                D3D.resize();
            }
            return 0;

        case WM_SYSCOMMAND:
            if ((w_param & 0xfff0) == SC_KEYMENU)
                return 0;
            break;

        case WM_NCHITTEST:
            return D3D.is_menu_open() ? HTCLIENT : HTTRANSPARENT;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }

        return DefWindowProcA(hwnd, msg, w_param, l_param);
    }
}

namespace app::d3d
{
    Overlay& Overlay::get()
    {
        static Overlay instance;
        return instance;
    }

    bool Overlay::create()
    {
        if (m_initialized)
            return true;

        if (!create_window_target())
            return false;

        if (!create_device())
        {
            destroy();
            return false;
        }

        create_render_target();

        if (!create_imgui())
        {
            destroy();
            return false;
        }

        m_running = true;
        m_initialized = true;

        set_click_through(!m_menu_open);

        return true;
    }

    void Overlay::destroy()
    {
        m_running = false;

        destroy_imgui();
        destroy_render_target();

        if (m_swap_chain)
        {
            m_swap_chain->SetFullscreenState(FALSE, nullptr);
            m_swap_chain->Release();
            m_swap_chain = nullptr;
        }

        if (m_device_context)
        {
            m_device_context->Release();
            m_device_context = nullptr;
        }

        if (m_device)
        {
            m_device->Release();
            m_device = nullptr;
        }

        if (m_hwnd)
        {
            DestroyWindow(m_hwnd);
            m_hwnd = nullptr;
        }

        if (m_window_class.lpszClassName)
        {
            UnregisterClassA(m_window_class.lpszClassName, m_window_class.hInstance);
            m_window_class = {};
        }

        m_initialized = false;
    }

    void Overlay::run()
    {
        if (!create())
            return;

        while (m_running)
        {
            process_messages();
            render();
        }

        destroy();
    }

    void Overlay::render()
    {
        if (!m_initialized)
            return;

        process_messages();

        if (GetAsyncKeyState(VK_DELETE) & 1)
            toggle_menu();

        update_window_bounds();

        begin_frame();

        if (m_show_crosshair)
            draw_crosshair();

        if (m_menu_open)
            draw_menu();

        end_frame();
    }

    void Overlay::resize()
    {
        if (!m_swap_chain)
            return;

        destroy_render_target();
        m_swap_chain->ResizeBuffers(0, m_width, m_height, DXGI_FORMAT_UNKNOWN, 0);
        create_render_target();
    }

    void Overlay::toggle_menu()
    {
        m_menu_open = !m_menu_open;
        set_click_through(!m_menu_open);
    }

    void Overlay::set_click_through(bool enabled)
    {
        if (!m_hwnd)
            return;

        static HWND previous_active_window = nullptr;
        LONG ex_style = GetWindowLongA(m_hwnd, GWL_EXSTYLE);

        if (enabled)
        {
            ex_style |= WS_EX_TRANSPARENT;
            SetWindowLongA(m_hwnd, GWL_EXSTYLE, ex_style);
            SetWindowPos(m_hwnd, HWND_TOPMOST, m_x, m_y, m_width, m_height, SWP_NOACTIVATE | SWP_FRAMECHANGED);

            if (previous_active_window && IsWindow(previous_active_window))
            {
                SetForegroundWindow(previous_active_window);
                previous_active_window = nullptr;
            }
        }
        else
        {
            HWND active = GetForegroundWindow();
            if (active != m_hwnd)
            {
                previous_active_window = active;
            }

            ex_style &= ~WS_EX_TRANSPARENT;
            SetWindowLongA(m_hwnd, GWL_EXSTYLE, ex_style);
            SetWindowPos(m_hwnd, HWND_TOPMOST, m_x, m_y, m_width, m_height, SWP_FRAMECHANGED);
            SetForegroundWindow(m_hwnd);
        }
    }

    bool Overlay::is_running() const
    {
        return m_running;
    }

    bool Overlay::is_menu_open() const
    {
        return m_menu_open;
    }

    bool Overlay::create_window_target()
    {
        m_x = GetSystemMetrics(SM_XVIRTUALSCREEN);
        m_y = GetSystemMetrics(SM_YVIRTUALSCREEN);
        m_width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        m_height = GetSystemMetrics(SM_CYVIRTUALSCREEN);

        m_window_class = {};
        m_window_class.cbSize = sizeof(WNDCLASSEXA);
        m_window_class.style = CS_CLASSDC;
        m_window_class.lpfnWndProc = overlay_window_proc;
        m_window_class.hInstance = GetModuleHandleA(nullptr);
        m_window_class.hCursor = LoadCursor(nullptr, IDC_ARROW);
        m_window_class.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        m_window_class.lpszClassName = "D3DOverlayWindow";

        if (!RegisterClassExA(&m_window_class) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            return false;

        m_hwnd = CreateWindowExA(
            WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
            m_window_class.lpszClassName,
            "D3D Overlay",
            WS_POPUP,
            m_x,
            m_y,
            m_width,
            m_height,
            nullptr,
            nullptr,
            m_window_class.hInstance,
            nullptr
        );

        if (!m_hwnd)
            return false;

        MARGINS margins{ -1, -1, -1, -1 };

        DwmExtendFrameIntoClientArea(m_hwnd, &margins);
        SetLayeredWindowAttributes(m_hwnd, RGB(0, 0, 0), 255, LWA_ALPHA);

        ShowWindow(m_hwnd, SW_SHOW);
        UpdateWindow(m_hwnd);

        SetWindowPos(
            m_hwnd,
            HWND_TOPMOST,
            m_x,
            m_y,
            m_width,
            m_height,
            SWP_NOACTIVATE | SWP_SHOWWINDOW
        );

        return true;
    }

    bool Overlay::create_device()
    {
        DXGI_SWAP_CHAIN_DESC swap_chain_desc{};
        swap_chain_desc.BufferCount = 2;
        swap_chain_desc.BufferDesc.Width = m_width;
        swap_chain_desc.BufferDesc.Height = m_height;
        swap_chain_desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        swap_chain_desc.BufferDesc.RefreshRate.Numerator = 0;
        swap_chain_desc.BufferDesc.RefreshRate.Denominator = 0;
        swap_chain_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swap_chain_desc.OutputWindow = m_hwnd;
        swap_chain_desc.SampleDesc.Count = 1;
        swap_chain_desc.SampleDesc.Quality = 0;
        swap_chain_desc.Windowed = TRUE;
        swap_chain_desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
        swap_chain_desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

        UINT create_device_flags = 0;

        D3D_FEATURE_LEVEL feature_level{};

        const D3D_FEATURE_LEVEL feature_levels[]
        {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_0
        };

        HRESULT result = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            create_device_flags,
            feature_levels,
            2,
            D3D11_SDK_VERSION,
            &swap_chain_desc,
            &m_swap_chain,
            &m_device,
            &feature_level,
            &m_device_context
        );

        return SUCCEEDED(result);
    }

    bool Overlay::create_imgui()
    {
        IMGUI_CHECKVERSION();

        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

        ImGui::StyleColorsDark();
        io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\tahoma.ttf", 14.0f);

        if (!ImGui_ImplWin32_Init(m_hwnd))
            return false;

        if (!ImGui_ImplDX11_Init(m_device, m_device_context))
            return false;

        return true;
    }

    void Overlay::destroy_imgui()
    {
        if (!ImGui::GetCurrentContext())
            return;

        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }

    void Overlay::create_render_target()
    {
        ID3D11Texture2D* back_buffer{};

        if (!m_swap_chain)
            return;

        if (FAILED(m_swap_chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer))))
            return;

        m_device->CreateRenderTargetView(back_buffer, nullptr, &m_render_target);
        back_buffer->Release();
    }

    void Overlay::destroy_render_target()
    {
        if (!m_render_target)
            return;

        if (m_device_context)
        {
            m_device_context->OMSetRenderTargets(0, nullptr, nullptr);
        }

        m_render_target->Release();
        m_render_target = nullptr;
    }

    void Overlay::process_messages()
    {
        MSG msg{};

        while (PeekMessageA(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                m_running = false;

            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }

    void Overlay::update_window_bounds()
    {
        int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
        int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
        int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);

        if (x == m_x && y == m_y && width == m_width && height == m_height)
            return;

        m_x = x;
        m_y = y;
        m_width = width;
        m_height = height;

        SetWindowPos(m_hwnd, HWND_TOPMOST, m_x, m_y, m_width, m_height, SWP_NOACTIVATE);

        resize();
    }

    void Overlay::begin_frame()
    {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
    }

    void Overlay::end_frame()
    {
        ImGui::Render();

        const float clear_color[4]
        {
            0.0f,
            0.0f,
            0.0f,
            0.0f
        };

        if (m_render_target)
        {
            m_device_context->OMSetRenderTargets(1, &m_render_target, nullptr);
            m_device_context->ClearRenderTargetView(m_render_target, clear_color);
        }

        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        m_swap_chain->Present(1, 0);
    }

    void Overlay::draw_menu()
    {
        app::ui::Window::draw();

        if (!m_menu_open)
            set_click_through(true);
    }

    void Overlay::draw_crosshair()
    {
        ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

        float center_x = static_cast<float>(m_width) * 0.5f;
        float center_y = static_cast<float>(m_height) * 0.5f;

        float size = m_crosshair_size;
        float gap = m_crosshair_gap;
        float thickness = m_crosshair_thickness;

        ImU32 color = ImGui::ColorConvertFloat4ToU32(
            ImVec4(
                m_crosshair_color[0],
                m_crosshair_color[1],
                m_crosshair_color[2],
                m_crosshair_color[3]
            )
        );

        draw_list->AddLine(
            ImVec2(center_x - gap - size, center_y),
            ImVec2(center_x - gap, center_y),
            color,
            thickness
        );

        draw_list->AddLine(
            ImVec2(center_x + gap, center_y),
            ImVec2(center_x + gap + size, center_y),
            color,
            thickness
        );

        draw_list->AddLine(
            ImVec2(center_x, center_y - gap - size),
            ImVec2(center_x, center_y - gap),
            color,
            thickness
        );

        draw_list->AddLine(
            ImVec2(center_x, center_y + gap),
            ImVec2(center_x, center_y + gap + size),
            color,
            thickness
        );
    }

    bool create()
    {
        return Overlay::get().create();
    }

    void destroy()
    {
        Overlay::get().destroy();
    }

    void run()
    {
        Overlay::get().run();
    }

    void render()
    {
        Overlay::get().render();
    }

    void toggle_menu()
    {
        Overlay::get().toggle_menu();
    }

    bool is_running()
    {
        return Overlay::get().is_running();
    }

    bool is_menu_open()
    {
        return Overlay::get().is_menu_open();
    }
}