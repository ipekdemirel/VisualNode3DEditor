/*******************************************************************************************
*
*   VisualNode3DEditor - Stage 1
*   raylib + Dear ImGui + rlImGui
*
*   Features:
*   - 3D viewport
*   - Entity hierarchy
*   - Inspector
*   - Add Cube / Add Sphere
*   - Delete selected entity
*   - Position / Rotation / Scale editing
*   - Color editing
*   - Orbit camera with right mouse button
*   - Zoom with mouse wheel
*
********************************************************************************************/

#include "raylib.h"
#include "raymath.h"

#include "imgui.h"
#include "rlImGui.h"
#include "NodeEditor3D.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

// ------------------------------------------------------------
// Application state
// ------------------------------------------------------------

static bool g_quit = false;
static bool g_showImGuiDemo = false;
static bool g_showGrid = true;
static bool g_showAxis = true;
static bool g_isPlaying = false;

// ------------------------------------------------------------
// Entity system
// ------------------------------------------------------------

enum class EntityType
{
    Cube,
    Sphere
};

struct Entity
{
    int id = 0;
    std::string name;
    EntityType type = EntityType::Cube;

    Vector3 position = { 0.0f, 0.5f, 0.0f };
    Vector3 rotation = { 0.0f, 0.0f, 0.0f };
    Vector3 scale = { 1.0f, 1.0f, 1.0f };

    Color color = { 70, 150, 255, 255 };
    bool visible = true;
};

static std::vector<Entity> g_entities;
static std::vector<Entity> g_editModeSnapshot;
static int g_nextEntityId = 1;
static int g_selectedEntityId = -1;

static Entity* FindEntity(int id)
{
    for (Entity& entity : g_entities)
    {
        if (entity.id == id)
        {
            return &entity;
        }
    }

    return nullptr;
}

static Entity* GetSelectedEntity()
{
    return FindEntity(g_selectedEntityId);
}

static int AddEntity(EntityType type)
{
    Entity entity;
    entity.id = g_nextEntityId++;
    entity.type = type;

    if (type == EntityType::Cube)
    {
        entity.name = "Cube " + std::to_string(entity.id);
        entity.color = Color{ 55, 145, 255, 255 };
        entity.position.y = 0.5f;
    }
    else
    {
        entity.name = "Sphere " + std::to_string(entity.id);
        entity.color = Color{ 235, 105, 145, 255 };
        entity.position.y = 0.75f;
    }

    entity.position.x =
        static_cast<float>(g_entities.size()) * 1.75f;

    g_entities.push_back(entity);
    NodeEditor3D::CreateGraphForEntity(entity.id);
    g_selectedEntityId = entity.id;

    return entity.id;
}

static void DeleteSelectedEntity()
{
    if (g_selectedEntityId < 0)
    {
        return;
    }

    const int entityIdToDelete = g_selectedEntityId;
    NodeEditor3D::DeleteGraphForEntity(entityIdToDelete);

    g_entities.erase(
        std::remove_if(
            g_entities.begin(),
            g_entities.end(),
            [entityIdToDelete](const Entity& entity)
            {
                return entity.id == entityIdToDelete;
            }
        ),
        g_entities.end()
    );

    if (g_entities.empty())
    {
        g_selectedEntityId = -1;
    }
    else
    {
        g_selectedEntityId = g_entities.front().id;
    }
}

static void StartPlayMode()
{
    if (g_isPlaying)
    {
        return;
    }

    g_editModeSnapshot = g_entities;
    g_isPlaying = true;
}

static void StopPlayMode()
{
    if (!g_isPlaying)
    {
        return;
    }

    g_entities = g_editModeSnapshot;
    g_editModeSnapshot.clear();
    g_isPlaying = false;

    if (FindEntity(g_selectedEntityId) == nullptr)
    {
        g_selectedEntityId =
            g_entities.empty() ? -1 : g_entities.front().id;
    }
}

static void ExecuteAllEntityGraphs()
{
    if (!g_isPlaying)
    {
        return;
    }

    for (Entity& entity : g_entities)
    {
        NodeEditor3D::ExecuteGraph(
            entity.id,
            entity.position.x,
            entity.position.y,
            entity.position.z
        );
    }
}

// ------------------------------------------------------------
// 3D viewport
// ------------------------------------------------------------

class SceneView
{
public:
    void Setup()
    {
        renderTexture =
            LoadRenderTexture(
                GetScreenWidth(),
                GetScreenHeight()
            );

        camera.target = Vector3{ 0.0f, 1.0f, 0.0f };
        camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        camera.fovy = 45.0f;
        camera.projection = CAMERA_PERSPECTIVE;

        UpdateCameraPosition();
    }

    void Shutdown()
    {
        UnloadRenderTexture(renderTexture);
    }

    void ResetCamera()
    {
        yaw = -0.7f;
        pitch = 0.35f;
        distance = 14.0f;
        camera.target = Vector3{ 0.0f, 1.0f, 0.0f };

        UpdateCameraPosition();
    }

    void ResizeIfNeeded()
    {
        if (!IsWindowResized())
        {
            return;
        }

        UnloadRenderTexture(renderTexture);

        renderTexture =
            LoadRenderTexture(
                GetScreenWidth(),
                GetScreenHeight()
            );
    }

    void UpdateInput()
    {
        if (!viewportHovered)
        {
            return;
        }

        const float wheel = GetMouseWheelMove();

        if (std::fabs(wheel) > 0.001f)
        {
            distance -= wheel * 1.25f;
            distance = std::clamp(distance, 3.0f, 60.0f);
        }

        // Keyboard zoom for laptops without a mouse wheel.
        if (
            IsKeyPressed(KEY_EQUAL) ||
            IsKeyPressed(KEY_KP_ADD)
            )
        {
            distance -= 1.25f;
        }

        if (
            IsKeyPressed(KEY_MINUS) ||
            IsKeyPressed(KEY_KP_SUBTRACT)
            )
        {
            distance += 1.25f;
        }

        distance = std::clamp(distance, 3.0f, 60.0f);

        const Vector2 mouseDelta =
            GetMouseDelta();

        const bool altDown =
            IsKeyDown(KEY_LEFT_ALT) ||
            IsKeyDown(KEY_RIGHT_ALT);

        const bool shiftDown =
            IsKeyDown(KEY_LEFT_SHIFT) ||
            IsKeyDown(KEY_RIGHT_SHIFT);

        // Touchpad orbit:
        // Alt + left-click drag.
        if (
            altDown &&
            !shiftDown &&
            IsMouseButtonDown(MOUSE_BUTTON_LEFT)
            )
        {
            yaw -= mouseDelta.x * 0.006f;
            pitch -= mouseDelta.y * 0.006f;

            pitch = std::clamp(
                pitch,
                -1.45f,
                1.45f
            );
        }

        // Touchpad pan:
        // Shift + left-click drag.
        if (
            shiftDown &&
            IsMouseButtonDown(MOUSE_BUTTON_LEFT)
            )
        {
            UpdateCameraPosition();

            const Vector3 forward =
                Vector3Normalize(
                    Vector3Subtract(
                        camera.target,
                        camera.position
                    )
                );

            const Vector3 right =
                Vector3Normalize(
                    Vector3CrossProduct(
                        forward,
                        camera.up
                    )
                );

            const Vector3 cameraUp =
                Vector3Normalize(
                    Vector3CrossProduct(
                        right,
                        forward
                    )
                );

            const float panSpeed =
                std::max(
                    0.0025f,
                    distance * 0.0015f
                );

            const Vector3 horizontalMove =
                Vector3Scale(
                    right,
                    -mouseDelta.x * panSpeed
                );

            const Vector3 verticalMove =
                Vector3Scale(
                    cameraUp,
                    mouseDelta.y * panSpeed
                );

            camera.target =
                Vector3Add(
                    camera.target,
                    Vector3Add(
                        horizontalMove,
                        verticalMove
                    )
                );
        }

        // Arrow keys also orbit the camera.
        const float keyboardOrbitSpeed = 0.025f;

        if (IsKeyDown(KEY_LEFT))
        {
            yaw += keyboardOrbitSpeed;
        }

        if (IsKeyDown(KEY_RIGHT))
        {
            yaw -= keyboardOrbitSpeed;
        }

        if (IsKeyDown(KEY_UP))
        {
            pitch += keyboardOrbitSpeed;
        }

        if (IsKeyDown(KEY_DOWN))
        {
            pitch -= keyboardOrbitSpeed;
        }

        pitch = std::clamp(
            pitch,
            -1.45f,
            1.45f
        );

        UpdateCameraPosition();
    }

    void Render()
    {
        BeginTextureMode(renderTexture);
        ClearBackground(Color{ 18, 21, 29, 255 });

        BeginMode3D(camera);

        DrawPlane(
            Vector3{ 0.0f, 0.0f, 0.0f },
            Vector2{ 60.0f, 60.0f },
            Color{ 42, 45, 55, 255 }
        );

        if (g_showGrid)
        {
            DrawGrid(60, 1.0f);
        }

        if (g_showAxis)
        {
            DrawLine3D(
                Vector3{ 0.0f, 0.02f, 0.0f },
                Vector3{ 6.0f, 0.02f, 0.0f },
                RED
            );

            DrawLine3D(
                Vector3{ 0.0f, 0.02f, 0.0f },
                Vector3{ 0.0f, 6.0f, 0.0f },
                GREEN
            );

            DrawLine3D(
                Vector3{ 0.0f, 0.02f, 0.0f },
                Vector3{ 0.0f, 0.02f, 6.0f },
                BLUE
            );
        }

        for (const Entity& entity : g_entities)
        {
            if (!entity.visible)
            {
                continue;
            }

            const bool selected =
                entity.id == g_selectedEntityId;

            if (entity.type == EntityType::Cube)
            {
                DrawCubeV(
                    entity.position,
                    entity.scale,
                    entity.color
                );

                DrawCubeWiresV(
                    entity.position,
                    entity.scale,
                    selected
                    ? YELLOW
                    : Color{ 15, 18, 24, 255 }
                );

                if (selected)
                {
                    DrawCubeWiresV(
                        entity.position,
                        Vector3{
                            entity.scale.x + 0.08f,
                            entity.scale.y + 0.08f,
                            entity.scale.z + 0.08f
                        },
                        GOLD
                    );
                }
            }
            else
            {
                const float radius =
                    std::max(
                        0.05f,
                        (entity.scale.x +
                            entity.scale.y +
                            entity.scale.z) / 6.0f
                    );

                DrawSphere(
                    entity.position,
                    radius,
                    entity.color
                );

                DrawSphereWires(
                    entity.position,
                    radius,
                    16,
                    16,
                    selected
                    ? YELLOW
                    : Color{ 15, 18, 24, 255 }
                );

                if (selected)
                {
                    DrawSphereWires(
                        entity.position,
                        radius + 0.04f,
                        16,
                        16,
                        GOLD
                    );
                }
            }
        }

        DrawCube(
            Vector3{ 0.0f, 0.05f, 0.0f },
            0.10f,
            0.10f,
            0.10f,
            RED
        );

        EndMode3D();
        EndTextureMode();
    }

    void DrawWindow(
        float x,
        float y,
        float width,
        float height
    )
    {
        ImGui::SetNextWindowPos(
            ImVec2(x, y),
            ImGuiCond_Always
        );

        ImGui::SetNextWindowSize(
            ImVec2(width, height),
            ImGuiCond_Always
        );

        ImGui::PushStyleVar(
            ImGuiStyleVar_WindowPadding,
            ImVec2(0.0f, 0.0f)
        );

        const ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse;

        if (ImGui::Begin("3D Viewport", nullptr, flags))
        {
            viewportHovered =
                ImGui::IsWindowHovered(
                    ImGuiHoveredFlags_RootAndChildWindows
                );

            rlImGuiImageRenderTextureFit(
                &renderTexture,
                true
            );

            const ImVec2 windowPosition =
                ImGui::GetWindowPos();

            ImGui::SetCursorScreenPos(
                ImVec2(
                    windowPosition.x + 14.0f,
                    windowPosition.y + 38.0f
                )
            );

            ImGui::BeginChild(
                "ViewportOverlay",
                ImVec2(250.0f, 54.0f),
                true,
                ImGuiWindowFlags_NoScrollbar
            );

            ImGui::TextUnformatted("SCENE VIEW");
            ImGui::TextDisabled(
                "Alt+Left Orbit | Shift+Left Pan | +/- Zoom | Arrows Orbit | Grid: %s",
                g_showGrid ? "On" : "Off"
            );

            ImGui::EndChild();
        }

        ImGui::End();
        ImGui::PopStyleVar();
    }

private:
    void UpdateCameraPosition()
    {
        const float horizontalDistance =
            std::cos(pitch) * distance;

        camera.position.x =
            camera.target.x +
            std::sin(yaw) * horizontalDistance;

        camera.position.y =
            camera.target.y +
            std::sin(pitch) * distance;

        camera.position.z =
            camera.target.z +
            std::cos(yaw) * horizontalDistance;
    }

private:
    RenderTexture2D renderTexture = { 0 };
    Camera3D camera = { 0 };

    bool viewportHovered = false;

    float yaw = -0.7f;
    float pitch = 0.35f;
    float distance = 14.0f;
};

static SceneView g_sceneView;

// ------------------------------------------------------------
// ImGui layout
// ------------------------------------------------------------

static void DrawMainMenu()
{
    if (!ImGui::BeginMainMenuBar())
    {
        return;
    }

    if (ImGui::BeginMenu("File"))
    {
        if (ImGui::MenuItem("New Scene", nullptr, false, !g_isPlaying))
        {
            NodeEditor3D::ClearAllGraphs();
            g_entities.clear();
            g_editModeSnapshot.clear();
            g_selectedEntityId = -1;
            g_nextEntityId = 1;
        }

        ImGui::Separator();

        if (ImGui::MenuItem("Exit"))
        {
            g_quit = true;
        }

        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Entity"))
    {
        if (ImGui::MenuItem("Add Cube", nullptr, false, !g_isPlaying))
        {
            AddEntity(EntityType::Cube);
        }

        if (ImGui::MenuItem("Add Sphere", nullptr, false, !g_isPlaying))
        {
            AddEntity(EntityType::Sphere);
        }

        ImGui::Separator();

        if (ImGui::MenuItem(
            "Delete Selected",
            "Delete",
            false,
            g_selectedEntityId >= 0 && !g_isPlaying
        ))
        {
            DeleteSelectedEntity();
        }

        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Window"))
    {
        ImGui::MenuItem(
            "ImGui Demo",
            nullptr,
            &g_showImGuiDemo
        );

        ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
}

static void DrawToolbar(
    float top,
    float width,
    float height
)
{
    ImGui::SetNextWindowPos(
        ImVec2(0.0f, top),
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        ImVec2(width, height),
        ImGuiCond_Always
    );

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin(
        "Toolbar",
        nullptr,
        flags
    );

    ImGui::BeginDisabled(g_isPlaying);

    if (ImGui::Button("Add Cube"))
    {
        AddEntity(EntityType::Cube);
    }

    ImGui::SameLine();

    if (ImGui::Button("Add Sphere"))
    {
        AddEntity(EntityType::Sphere);
    }

    ImGui::SameLine();

    ImGui::BeginDisabled(g_selectedEntityId < 0);

    if (ImGui::Button("Delete Selected"))
    {
        DeleteSelectedEntity();
    }

    ImGui::EndDisabled();
    ImGui::EndDisabled();

    ImGui::SameLine();

    ImGui::BeginDisabled(g_isPlaying);
    if (ImGui::Button("Play"))
    {
        StartPlayMode();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();

    ImGui::BeginDisabled(!g_isPlaying);
    if (ImGui::Button("Stop"))
    {
        StopPlayMode();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();

    ImGui::TextColored(
        g_isPlaying
        ? ImVec4(0.35f, 1.0f, 0.45f, 1.0f)
        : ImVec4(1.0f, 0.75f, 0.25f, 1.0f),
        g_isPlaying ? "PLAY MODE" : "EDIT MODE"
    );

    ImGui::SameLine();

    if (ImGui::Button("Reset Camera"))
    {
        g_sceneView.ResetCamera();
    }

    ImGui::SameLine();
    ImGui::Checkbox("Grid", &g_showGrid);

    ImGui::SameLine();
    ImGui::Checkbox("Axis", &g_showAxis);

    ImGui::SameLine();
    ImGui::TextDisabled(
        "Entities: %d",
        static_cast<int>(g_entities.size())
    );

    ImGui::SameLine();
    ImGui::TextDisabled(
        " | Alt+Left: Orbit | Shift+Left: Pan | +/-: Zoom"
    );

    ImGui::End();
}

static void DrawHierarchy(
    float x,
    float y,
    float width,
    float height
)
{
    ImGui::SetNextWindowPos(
        ImVec2(x, y),
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        ImVec2(width, height),
        ImGuiCond_Always
    );

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin(
        "Hierarchy",
        nullptr,
        flags
    );

    ImGui::TextDisabled("SCENE ENTITIES");
    ImGui::Separator();

    if (g_entities.empty())
    {
        ImGui::TextDisabled(
            "No entity yet.\nUse Add Cube or Add Sphere."
        );
    }

    for (Entity& entity : g_entities)
    {
        ImGui::PushID(entity.id);

        const bool selected =
            entity.id == g_selectedEntityId;

        if (
            ImGui::Selectable(
                entity.name.c_str(),
                selected
            )
            )
        {
            g_selectedEntityId = entity.id;
        }

        ImGui::PopID();
    }

    ImGui::End();
}

static void DrawInspector(
    float x,
    float y,
    float width,
    float height
)
{
    ImGui::SetNextWindowPos(
        ImVec2(x, y),
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        ImVec2(width, height),
        ImGuiCond_Always
    );

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin(
        "Inspector",
        nullptr,
        flags
    );

    Entity* entity = GetSelectedEntity();

    if (entity == nullptr)
    {
        ImGui::TextDisabled(
            "Select an entity from Hierarchy."
        );

        ImGui::End();
        return;
    }

    ImGui::Text("Entity ID: %d", entity->id);
    ImGui::SameLine();
    ImGui::TextDisabled(
        "| %s",
        entity->type == EntityType::Cube ? "Cube" : "Sphere"
    );

    if (g_isPlaying)
    {
        ImGui::TextColored(
            ImVec4(0.35f, 1.0f, 0.45f, 1.0f),
            "PLAY MODE - Values are read-only"
        );
    }

    ImGui::BeginDisabled(g_isPlaying);

    if (ImGui::CollapsingHeader(
        "General",
        ImGuiTreeNodeFlags_DefaultOpen
    ))
    {
        char nameBuffer[128];

        std::snprintf(
            nameBuffer,
            sizeof(nameBuffer),
            "%s",
            entity->name.c_str()
        );

        if (ImGui::InputText(
            "Name",
            nameBuffer,
            sizeof(nameBuffer)
        ))
        {
            entity->name = nameBuffer;
        }

        ImGui::Checkbox("Visible", &entity->visible);
    }

    if (ImGui::CollapsingHeader(
        "Transform",
        ImGuiTreeNodeFlags_DefaultOpen
    ))
    {
        ImGui::DragFloat3(
            "Position",
            &entity->position.x,
            0.05f
        );

        ImGui::DragFloat3(
            "Rotation",
            &entity->rotation.x,
            1.0f
        );

        ImGui::DragFloat3(
            "Scale",
            &entity->scale.x,
            0.05f,
            0.05f,
            20.0f
        );

        entity->scale.x = std::max(entity->scale.x, 0.05f);
        entity->scale.y = std::max(entity->scale.y, 0.05f);
        entity->scale.z = std::max(entity->scale.z, 0.05f);
    }

    if (ImGui::CollapsingHeader(
        "Appearance",
        ImGuiTreeNodeFlags_DefaultOpen
    ))
    {
        float color[4] =
        {
            entity->color.r / 255.0f,
            entity->color.g / 255.0f,
            entity->color.b / 255.0f,
            entity->color.a / 255.0f
        };

        if (ImGui::ColorEdit4("Color", color))
        {
            entity->color = Color
            {
                static_cast<unsigned char>(
                    std::clamp(color[0], 0.0f, 1.0f) * 255.0f
                ),
                static_cast<unsigned char>(
                    std::clamp(color[1], 0.0f, 1.0f) * 255.0f
                ),
                static_cast<unsigned char>(
                    std::clamp(color[2], 0.0f, 1.0f) * 255.0f
                ),
                static_cast<unsigned char>(
                    std::clamp(color[3], 0.0f, 1.0f) * 255.0f
                )
            };
        }
    }

    ImGui::EndDisabled();
    ImGui::Spacing();

    if (ImGui::CollapsingHeader(
        "Node Graph",
        ImGuiTreeNodeFlags_DefaultOpen
    ))
    {
        const float graphHeight =
            std::max(
                330.0f,
                ImGui::GetContentRegionAvail().y - 42.0f
            );

        NodeEditor3D::DrawEmbedded(
            ImGui::GetContentRegionAvail().x,
            graphHeight,
            entity->id,
            g_isPlaying,
            entity->position.x,
            entity->position.y,
            entity->position.z
        );
    }

    ImGui::Spacing();
    ImGui::BeginDisabled(g_isPlaying);

    if (ImGui::Button(
        "Delete Entity",
        ImVec2(-1.0f, 0.0f)
    ))
    {
        DeleteSelectedEntity();
    }

    ImGui::EndDisabled();
    ImGui::End();
}

static void DrawStatusBar(
    float top,
    float width,
    float height
)
{
    ImGui::SetNextWindowPos(
        ImVec2(0.0f, top),
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        ImVec2(width, height),
        ImGuiCond_Always
    );

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin(
        "StatusBar",
        nullptr,
        flags
    );

    ImGui::TextDisabled(
        "VisualNode3DEditor | Mode: %s | FPS: %d | Selected Entity: %d",
        g_isPlaying ? "PLAY" : "EDIT",
        GetFPS(),
        g_selectedEntityId
    );

    ImGui::End();
}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------

int main()
{
    const int initialWidth = 1600;
    const int initialHeight = 900;

    SetConfigFlags(
        FLAG_MSAA_4X_HINT |
        FLAG_VSYNC_HINT |
        FLAG_WINDOW_RESIZABLE
    );

    InitWindow(
        initialWidth,
        initialHeight,
        "Visual Node 3D Editor"
    );

    SetTargetFPS(144);

    rlImGuiSetup(true);

    ImGui::GetIO().ConfigWindowsMoveFromTitleBarOnly = true;
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 5.0f;
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;

    g_sceneView.Setup();
    NodeEditor3D::Initialize();

    AddEntity(EntityType::Cube);

    while (!WindowShouldClose() && !g_quit)
    {
        g_sceneView.ResizeIfNeeded();
        g_sceneView.UpdateInput();
        ExecuteAllEntityGraphs();
        g_sceneView.Render();

        BeginDrawing();
        ClearBackground(Color{ 22, 24, 30, 255 });

        rlImGuiBegin();

        DrawMainMenu();

        const float screenWidth =
            static_cast<float>(GetScreenWidth());

        const float screenHeight =
            static_cast<float>(GetScreenHeight());

        const float menuHeight =
            ImGui::GetFrameHeight();

        const float toolbarHeight = 52.0f;
        const float statusHeight = 32.0f;
        const float hierarchyWidth = 250.0f;

        const float inspectorWidth =
            std::clamp(
                screenWidth * 0.42f,
                560.0f,
                760.0f
            );

        const float contentTop =
            menuHeight + toolbarHeight;

        const float contentHeight =
            screenHeight -
            contentTop -
            statusHeight;

        DrawToolbar(
            menuHeight,
            screenWidth,
            toolbarHeight
        );

        DrawHierarchy(
            0.0f,
            contentTop,
            hierarchyWidth,
            contentHeight
        );

        g_sceneView.DrawWindow(
            hierarchyWidth,
            contentTop,
            screenWidth -
            hierarchyWidth -
            inspectorWidth,
            contentHeight
        );

        DrawInspector(
            screenWidth - inspectorWidth,
            contentTop,
            inspectorWidth,
            contentHeight
        );

        DrawStatusBar(
            screenHeight - statusHeight,
            screenWidth,
            statusHeight
        );

        if (g_showImGuiDemo)
        {
            ImGui::ShowDemoWindow(
                &g_showImGuiDemo
            );
        }

        rlImGuiEnd();

        EndDrawing();
    }

    NodeEditor3D::Shutdown();
    g_sceneView.Shutdown();

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}
