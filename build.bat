:: build.bat
@echo off
call loadenv.bat

echo %sdl2_lib_path_x86%
echo %sdl2_lib_path_x64%
echo %sdl2_include_path%
echo %msvcl_build_path%
echo %tcc_winapi_include_path%
echo %tcc_lib_path%
echo %libs%
echo %llvm_path%

set PATH=%llvm_path%;%PATH%

if not exist build\clang_x86 mkdir build\clang_x86 
if not exist build\clang_x86\SDL2.dll copy %sdl2_lib_path_x86%\SDL2.dll build\clang_x86
pushd build\clang_x86
clang -v -o code.exe -target i686-pc-windows-msvc -I"%sdl2_include_path%" ..\..\code.c ^
-L"%sdl2_lib_path_x86%" -lSDL2 -Wl,/SUBSYSTEM:CONSOLE,/MACHINE:X86

if not exist build\clang_x64 mkdir build\clang_x64 
if not exist build\clang_x64\SDL2.dll copy %sdl2_lib_path_x64%\SDL2.dll build\clang_x64
pushd build\clang_x64
clang -v -o code.exe -target x86_64-pc-windows-msvc -I"%sdl2_include_path%" ..\..\code.c ^
-L"%sdl2_lib_path_x64%" -lSDL2 -Wl,/SUBSYSTEM:CONSOLE,/MACHINE:X64

if not exist build\msvcl_x86 mkdir build\msvcl_x86 
if not exist build\msvcl_x86\SDL2.dll copy %sdl2_lib_path_x86%\SDL2.dll build\msvcl_x86
if not defined VSINSTALLDIR (
  call %msvcl_build_path%\vcvarsall.bat x86
)
pushd build\msvcl_x86
cl /I"%sdl2_include_path%" /Za /Tc ^
..\..\code.c /link /LIBPATH:"%sdl2_lib_path_x86%" ^
SDL2main.lib SDL2.lib kernel32.lib user32.lib shell32.lib ^
/MACHINE:X86 /SUBSYSTEM:CONSOLE /OUT:code.exe

if not exist build\msvcl_x64 mkdir build\msvcl_x64 
if not exist build\msvcl_x64\SDL2.dll copy %sdl2_lib_path_x64%\SDL2.dll build\msvcl_x64
call %msvcl_build_path%\vcvarsall.bat x64
pushd build\msvcl_x64
cl /I"%sdl2_include_path%" /Za /Tc ^
..\..\code.c /link /LIBPATH:"%sdl2_lib_path_x64%" ^
SDL2main.lib SDL2.lib kernel32.lib user32.lib shell32.lib ^
/MACHINE:X64 /SUBSYSTEM:CONSOLE /OUT:code.exe

pause
