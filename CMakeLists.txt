cmake_minimum_required(VERSION 3.15)
project(MenuLoader)

set(CMAKE_CXX_STANDARD 17)

# Включаем Unicode
add_compile_definitions(UNICODE _UNICODE)

add_executable(MenuLoader 
    src/main.cpp 
    src/screamer.cpp 
    src/cheat_menu.cpp 
    src/autostart.cpp 
    src/injector.cpp
    res/resource.rc # Если ты создал этот файл
)
# Добавили shlwapi, msimg32, gdiplus
target_link_libraries(MenuLoader PRIVATE user32 kernel32 psapi dwmapi gdi32 comctl32 msimg32 gdiplus shlwapi)

add_library(RobloxCheat SHARED 
    dll/RobloxCheat.cpp 
    dll/dllmain.cpp
)
target_link_libraries(RobloxCheat PRIVATE user32 kernel32)
