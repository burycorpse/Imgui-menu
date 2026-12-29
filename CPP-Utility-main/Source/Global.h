#pragma once

#include <windows.h>
#include <shlobj.h>
#include <immintrin.h>
#include <intrin.h> 
#include <Psapi.h>
#include <wtypes.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <d3dcompiler.h>

#include <cstdint>
#include <type_traits>
#include <string>
#include <filesystem>
#include <ranges>
#include <span>
#include <functional> 
#include <stdexcept> 
#include <mutex>
#include <deque>
#include <iostream>
#include <unordered_set>
#include <fstream>
#include <map>
#include <array>
#include <typeindex>
#define APP "App"


#include "SDK/ImGui/imgui.h"	
#include "SDK/ImGui/imgui_internal.h"
#include "SDK/ImGui/imgui_impl_dx11.h"
#include "SDK/ImGui/imgui_impl_win32.h"

#include "SDK/Types.h"
#include "SDK/Util/Util.h"
#include "SDK/Util/Cmd.h"
#include "SDK/Util/Input.h"
#include "SDK/Fibers/Fiber.h"
#include "SDK/Fibers/Manager.h"
#include "SDK/Fibers/Queue.h"

namespace app 
{

}

using namespace std::chrono_literals;