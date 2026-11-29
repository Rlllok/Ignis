@echo off

rem --- Unpack Arguments ---
for %%a in (%*) do set "%%a=1"

rem --- Prepare Build Directory ---
if not exist build mkdir build
@echo Copy data.
xcopy /y /q /s /e /i data .\build\data

rem --- Build Settings ---
set compiler=clang -std=c11
set clang_turnoff_warnings=-Wno-deprecated-declarations -Wno-gnu-anonymous-struct -Wno-unused-function -Wno-gnu-zero-variadic-macro-arguments -Wno-missing-braces -Wno-strict-prototypes
rem set clang_flags=-Wall -Wconversion %clang_turnoff_warnings% -pedantic -g -I..\code\ -L..\code\
set include_flags=-I.\code\ -I.\code\third_party\include\
set link_flags=-L.\code\third_party\lib\ -lole32.lib -lwinmm.lib -luser32.lib -lvulkan\vulkan-1.lib -lglslang\GenericCodeGen.lib -lglslang\glslang.lib -lglslang\glslang-default-resource-limits.lib -lglslang\MachineIndependent.lib -lglslang\OSDependent.lib -lglslang\SPIRV.lib -lglslang\SPIRV-Tools.lib -lglslang\SPIRV-Tools-opt.lib -lglslang\SPIRV-tools-opt.lib -lglslang\SPVRemapper.lib
set clang_flags=-DIGNIS_DEBUG -Wall %clang_turnoff_warnings% -fuse-ld=lld -pedantic -fms-runtime-lib=dll_dbg -g
set build_flags=-DIGNIS_PLATFORM_WIN32 -DIGNIS_ARCHITECTURE_X86 -DIGNIS_VULKAN_DEBUG

rem --- Build ---
@echo.
@echo **************************************************
@echo Compilation started.
@echo **************************************************
@echo.

if "%ignis%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\ignis\main.c  -o build\ignis.exe
if "%shade%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\shade.c  -o build\shade.exe
if "%config%" == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\config.c  -o build\config.exe
if "%ember%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\ember\ember.c -o build\ember.exe
if "%string%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags% .\code\app\string.c  -o build\string.exe
if "%topdown%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\topdown\topdown.c  -o build\topdown.exe
if "%triangle%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\triangle.c  -o build\triangle.exe
if "%asteroids%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\asteroids.c  -o build\asteroids.exe
if "%gpu_demo%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\gpu_demo.c  -o build\gpu_demo.exe
if "%macos%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\macos.c  -o build\macos.exe
if "%ui_demo%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\app\ui_demo.c  -o build\ui_demo.exe
if "%rolling_ball%"  == "1" %compiler% %build_flags% %clang_flags% %include_flags% %link_flags%  .\code\rolling_ball\main.c -o build\rolling_ball.exe

@echo.
@echo **************************************************
@echo Compilation ended.
@echo **************************************************
@echo.

rem --- Unset Flags for Arguments ---
for %%a in (%*) do set "%%a=0"
