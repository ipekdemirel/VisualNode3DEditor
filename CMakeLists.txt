cmake_minimum_required(VERSION 3.20)

project(
    VisualNode3DEditor
    VERSION 1.0.0
    LANGUAGES C CXX
)

# ============================================================
# Genel proje ayarları
# ============================================================

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ============================================================
# Yerel bağımlılık klasörleri
# ============================================================

set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/raylib-6.0")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/imgui-1.92.7")

if(NOT EXISTS "${RAYLIB_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "raylib bulunamadi: ${RAYLIB_DIR}\n"
        "Proje kok dizininde raylib-6.0 klasoru bulunmalidir."
    )
endif()

if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
    message(FATAL_ERROR
        "Dear ImGui bulunamadi: ${IMGUI_DIR}\n"
        "Proje kok dizininde imgui-1.92.7 klasoru bulunmalidir."
    )
endif()

# ============================================================
# raylib 6.0
# ============================================================

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

add_subdirectory(
    "${RAYLIB_DIR}"
    "${CMAKE_BINARY_DIR}/raylib-build"
)

if(TARGET raylib)
    set_target_properties(
        raylib
        PROPERTIES
        FOLDER "Dependencies"
    )
endif()

# ============================================================
# Dear ImGui 1.92.7
# ============================================================

add_library(
    imgui
    STATIC

    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"

    "${IMGUI_DIR}/imgui.h"
    "${IMGUI_DIR}/imgui_internal.h"
    "${IMGUI_DIR}/imconfig.h"
    "${IMGUI_DIR}/imstb_rectpack.h"
    "${IMGUI_DIR}/imstb_textedit.h"
    "${IMGUI_DIR}/imstb_truetype.h"
)

target_include_directories(
    imgui
    PUBLIC
    "${IMGUI_DIR}"
)

target_compile_definitions(
    imgui
    PUBLIC
    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
    IMGUI_DISABLE_OBSOLETE_KEYIO
)

set_target_properties(
    imgui
    PROPERTIES
    FOLDER "Dependencies"
)

# ============================================================
# rlImGui
# ============================================================

add_library(
    rlImGui
    STATIC

    rlImGui.cpp
    rlImGui.h
    rlImGuiColors.h
    imgui_impl_raylib.h
)

target_include_directories(
    rlImGui
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${IMGUI_DIR}"
    "${RAYLIB_DIR}/src"
)

target_link_libraries(
    rlImGui
    PUBLIC
    imgui
    raylib
)

target_compile_definitions(
    rlImGui
    PUBLIC
    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
    IMGUI_DISABLE_OBSOLETE_KEYIO
)

set_target_properties(
    rlImGui
    PROPERTIES
    FOLDER "Dependencies"
)

# ============================================================
# imnodes
# ============================================================

add_library(
    imnodes
    STATIC

    imnodes/imnodes.cpp
    imnodes/imnodes.h
    imnodes/imnodes_internal.h
)

target_include_directories(
    imnodes
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/imnodes"
    "${IMGUI_DIR}"
)

target_link_libraries(
    imnodes
    PUBLIC
    imgui
)

target_compile_definitions(
    imnodes
    PUBLIC
    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
    IMGUI_DISABLE_OBSOLETE_KEYIO
)

set_target_properties(
    imnodes
    PROPERTIES
    FOLDER "Dependencies"
)

# ============================================================
# VisualNode3DEditor uygulaması
# ============================================================

add_executable(
    VisualNode3DEditor

    src/editor.cpp
    src/NodeEditor3D.cpp
    include/NodeEditor3D.h
)

target_include_directories(
    VisualNode3DEditor
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/imnodes"
    "${IMGUI_DIR}"
    "${RAYLIB_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(
    VisualNode3DEditor
    PRIVATE
    rlImGui
    imnodes
    raylib
)

target_compile_definitions(
    VisualNode3DEditor
    PRIVATE
    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
    IMGUI_DISABLE_OBSOLETE_KEYIO
)

if(WIN32)
    target_compile_definitions(
        VisualNode3DEditor
        PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
    )
endif()

# ============================================================
# Visual Studio ayarları
# ============================================================

set_target_properties(
    VisualNode3DEditor
    PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

set_property(
    DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}"
    PROPERTY
    VS_STARTUP_PROJECT VisualNode3DEditor
)

# ============================================================
# Çıktı klasörleri
# ============================================================

set_target_properties(
    VisualNode3DEditor
    PROPERTIES

    RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/bin"

    RUNTIME_OUTPUT_DIRECTORY_DEBUG
    "${CMAKE_BINARY_DIR}/bin/Debug"

    RUNTIME_OUTPUT_DIRECTORY_RELEASE
    "${CMAKE_BINARY_DIR}/bin/Release"

    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO
    "${CMAKE_BINARY_DIR}/bin/RelWithDebInfo"

    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL
    "${CMAKE_BINARY_DIR}/bin/MinSizeRel"
)