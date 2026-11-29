#pragma once

#include "os_memory.h"
#include "os_gfx.h"
#include "os_audio.h"
#include "os_filesystem.h"

#if IGNIS_PLATFORM_LINUX
#endif 

#if IGNIS_PLATFORM_WIN32
#include <windows.h>
#include "win32/os_win32_audio.h"
#endif

#ifdef IGNIS_PLATFORM_MACOS
#endif // IGNIS_PLATFORM_MACOS
