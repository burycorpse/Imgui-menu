#include "Global.h"
#include "D3D/D3D.h"

using namespace app;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR pCmdLine, int nCmdShow)
{
    Fiber::ensure_thread_is_a_fiber();
        cmd::create(APP);

    cmd::sub_header(std::format("{} {}",
        cmd::detail::colorize("App:", Color(0xffffff)),
        cmd::detail::colorize("Example", Color(0x6c98ff))
    ));

    cmd::sub_header(std::format("{} {}",
        cmd::detail::colorize("Unload Key:", Color(0xffffff)),
        cmd::detail::colorize("F12", Color(0x6c98ff))
    ));

    cmd::raw_send("________________________________________________\n");
    
    if (app::d3d::create())
    {
        while (app::d3d::is_running())
            app::d3d::render();

        app::d3d::destroy();
    }

    cmd::destroy();

    return 0;
}
