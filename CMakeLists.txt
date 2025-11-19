cmake_minimum_required(VERSION 3.16)
project(hoyosyncloader LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Пути
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/libs/imgui-1.92.4")

# Имгуи файлы
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
)

# Твои файлы
file(GLOB_RECURSE PROJECT_SOURCES
    "${SRC_DIR}/overlay/*.cpp"
    "${SRC_DIR}/overlay/*.h"
)

add_executable(hoyosyncloader
    ${PROJECT_SOURCES}
    ${IMGUI_SOURCES}
 "src/overlay/ImguiLayer.cpp" "src/overlay/Renderer.cpp" "src/overlay/BaseUtilites.h" "src/overlay/BaseUtilites.cpp")

# Include-пути
target_include_directories(hoyosyncloader PRIVATE
    ${SRC_DIR}
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

# Линкуем Win32 + DirectX11 (идут в Windows SDK)
target_link_libraries(hoyosyncloader PRIVATE
    d3d11
    dxgi
    dxguid
)

# Явно укажем, что это Win32-приложение
if (MSVC)
    target_link_options(hoyosyncloader PRIVATE "/SUBSYSTEM:WINDOWS")
endif()
