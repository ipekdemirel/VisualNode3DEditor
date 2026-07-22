cmake_minimum_required(VERSION 3.20)

project(
    NovaEditor
    VERSION 1.0.0
    DESCRIPTION "A lightweight 3D game editor built with C++, raylib and Dear ImGui"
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

# Derlenen programların yerleştirileceği klasörler
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

foreach(CONFIG_TYPE Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER "${CONFIG_TYPE}" CONFIG_TYPE_UPPER)

    set(
        CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER}
        "${CMAKE_BINARY_DIR}/bin/${CONFIG_TYPE}"
    )

    set(
        CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER}
        "${CMAKE_BINARY_DIR}/lib/${CONFIG_TYPE}"
    )

    set(
        CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_TYPE_UPPER}
        "${CMAKE_BINARY_DIR}/lib/${CONFIG_TYPE}"
    )
endforeach()

# ============================================================
# Yerel bağımlılık klasörleri
# ============================================================

set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/raylib-6.0")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/imgui-1.92.7")
set(IMNODES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/imnodes")

if(NOT EXISTS "${RAYLIB_DIR}/CMakeLists.txt")
    message(
        FATAL_ERROR
        "raylib bulunamadi: ${RAYLIB_DIR}\n"
        "NovaEditor ana klasorunde raylib-6.0 klasoru bulunmalidir."
    )
endif()

if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
    message(
        FATAL_ERROR
        "Dear ImGui bulunamadi: ${IMGUI_DIR}\n"
        "NovaEditor ana klasorunde imgui-1.92.7 klasoru bulunmalidir."
    )
endif()

if(NOT EXISTS "${IMNODES_DIR}/imnodes.cpp")
    message(
        FATAL_ERROR
        "imnodes bulunamadi: ${IMNODES_DIR}\n"
        "NovaEditor ana klasorunde imnodes klasoru bulunmalidir."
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

    "${CMAKE_CURRENT_SOURCE_DIR}/rlImGui.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/rlImGui.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/rlImGuiColors.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_raylib.h"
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

    "${IMNODES_DIR}/imnodes.cpp"
    "${IMNODES_DIR}/imnodes.h"
    "${IMNODES_DIR}/imnodes_internal.h"
)

target_include_directories(
    imnodes
    PUBLIC
    "${IMNODES_DIR}"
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
# Nova Editor uygulaması
# ============================================================

add_executable(
    NovaEditor

    "${CMAKE_CURRENT_SOURCE_DIR}/src/editor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/NodeEditor3D.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/NodeEditor3D.h"
)

target_include_directories(
    NovaEditor
    PRIVATE

    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/imnodes"
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${IMGUI_DIR}"
    "${RAYLIB_DIR}/src"
)

target_link_libraries(
    NovaEditor
    PRIVATE

    rlImGui
    imnodes
    raylib
)

target_compile_definitions(
    NovaEditor
    PRIVATE

    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
    IMGUI_DISABLE_OBSOLETE_KEYIO
)

if(WIN32)
    target_compile_definitions(
        NovaEditor
        PRIVATE

        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
    )
endif()

# ============================================================
# Kaynak dosyalarını Visual Studio'da gruplandır
# ============================================================

source_group(
    "Source Files"
    FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/editor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/NodeEditor3D.cpp"
)

source_group(
    "Header Files"
    FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/include/NodeEditor3D.h"
)

# ============================================================
# Visual Studio ve çalışma dizini ayarları
# ============================================================

set_target_properties(
    NovaEditor
    PROPERTIES

    OUTPUT_NAME "NovaEditor"

    VS_DEBUGGER_WORKING_DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

set_property(
    DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}"
    PROPERTY
    VS_STARTUP_PROJECT NovaEditor
)

# ============================================================
# Resources klasörünü derleme çıktısına kopyala
# ============================================================

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/resources")
    add_custom_command(
        TARGET NovaEditor
        POST_BUILD

        COMMAND
        "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:NovaEditor>/resources"

        COMMENT
        "Nova Editor resources klasoru kopyalaniyor..."
    )
endif()

# Visual graph dosyası mevcutsa çıktıya kopyala
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/VisualNode3DGraph.vng")
    add_custom_command(
        TARGET NovaEditor
        POST_BUILD

        COMMAND
        "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/VisualNode3DGraph.vng"
        "$<TARGET_FILE_DIR:NovaEditor>/VisualNode3DGraph.vng"

        COMMENT
        "VisualNode3DGraph.vng kopyalaniyor..."
    )
endif()

# ============================================================
# Bilgilendirme
# ============================================================

message(STATUS "==========================================")
message(STATUS "Project        : Nova Editor")
message(STATUS "Version        : ${PROJECT_VERSION}")
message(STATUS "C++ Standard   : C++${CMAKE_CXX_STANDARD}")
message(STATUS "Build directory: ${CMAKE_BINARY_DIR}")
message(STATUS "==========================================")