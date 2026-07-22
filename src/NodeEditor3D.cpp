#include "NodeEditor3D.h"

#include "imgui.h"
#include "imnodes.h"

#include <algorithm>
#include <unordered_map>
#include <vector>

namespace
{
    struct Link
    {
        int id = 0;
        int startAttribute = 0;
        int endAttribute = 0;
    };

    struct EntityGraph
    {
        float numberA = 5.0f;
        float numberB = 2.0f;
        std::vector<Link> links;
        int nextLinkId = 1000;
        bool positionsPending = true;
    };

    constexpr int NUMBER_A_NODE = 1;
    constexpr int NUMBER_B_NODE = 2;
    constexpr int ADD_NODE = 3;
    constexpr int SET_POSITION_X_NODE = 4;

    constexpr int NUMBER_A_OUTPUT = 11;
    constexpr int NUMBER_B_OUTPUT = 21;
    constexpr int ADD_INPUT_A = 31;
    constexpr int ADD_INPUT_B = 32;
    constexpr int ADD_OUTPUT = 33;
    constexpr int SET_POSITION_X_INPUT = 41;

    constexpr int ENTITY_ID_STRIDE = 10000;

    int MakeEntityScopedId(int entityId, int localId)
    {
        return entityId * ENTITY_ID_STRIDE + localId;
    }

    int ToLocalId(int entityId, int scopedId)
    {
        return scopedId - entityId * ENTITY_ID_STRIDE;
    }

    std::unordered_map<int, EntityGraph> g_graphs;
    int g_lastDrawnEntityId = -1;

    bool IsOutput(int id)
    {
        return id == NUMBER_A_OUTPUT ||
            id == NUMBER_B_OUTPUT ||
            id == ADD_OUTPUT;
    }

    bool IsInput(int id)
    {
        return id == ADD_INPUT_A ||
            id == ADD_INPUT_B ||
            id == SET_POSITION_X_INPUT;
    }

    const Link* FindInputLink(const EntityGraph& graph, int inputId)
    {
        for (const Link& link : graph.links)
        {
            if (link.endAttribute == inputId)
            {
                return &link;
            }
        }

        return nullptr;
    }

    bool LinkExists(
        const EntityGraph& graph,
        int startId,
        int endId
    )
    {
        for (const Link& link : graph.links)
        {
            if (
                link.startAttribute == startId &&
                link.endAttribute == endId
                )
            {
                return true;
            }
        }

        return false;
    }

    bool ConnectionAllowed(int startId, int endId)
    {
        if (!IsOutput(startId) || !IsInput(endId))
        {
            return false;
        }

        if (
            (startId == NUMBER_A_OUTPUT || startId == NUMBER_B_OUTPUT) &&
            (endId == ADD_INPUT_A || endId == ADD_INPUT_B)
            )
        {
            return true;
        }

        return
            startId == ADD_OUTPUT &&
            endId == SET_POSITION_X_INPUT;
    }

    void RemoveLinksEndingAt(EntityGraph& graph, int inputId)
    {
        graph.links.erase(
            std::remove_if(
                graph.links.begin(),
                graph.links.end(),
                [inputId](const Link& link)
                {
                    return link.endAttribute == inputId;
                }
            ),
            graph.links.end()
        );
    }

    void AddLink(EntityGraph& graph, int startId, int endId)
    {
        if (!ConnectionAllowed(startId, endId))
        {
            return;
        }

        RemoveLinksEndingAt(graph, endId);

        if (LinkExists(graph, startId, endId))
        {
            return;
        }

        graph.links.push_back(
            { graph.nextLinkId++, startId, endId }
        );
    }

    void ResetGraph(EntityGraph& graph)
    {
        graph.numberA = 5.0f;
        graph.numberB = 2.0f;
        graph.links.clear();
        graph.nextLinkId = 1000;
        graph.positionsPending = true;

        AddLink(graph, NUMBER_A_OUTPUT, ADD_INPUT_A);
        AddLink(graph, NUMBER_B_OUTPUT, ADD_INPUT_B);
        AddLink(graph, ADD_OUTPUT, SET_POSITION_X_INPUT);
    }

    void DeleteLink(EntityGraph& graph, int linkId)
    {
        graph.links.erase(
            std::remove_if(
                graph.links.begin(),
                graph.links.end(),
                [linkId](const Link& link)
                {
                    return link.id == linkId;
                }
            ),
            graph.links.end()
        );
    }

    bool ReadNumber(
        const EntityGraph& graph,
        int outputId,
        float& value
    )
    {
        if (outputId == NUMBER_A_OUTPUT)
        {
            value = graph.numberA;
            return true;
        }

        if (outputId == NUMBER_B_OUTPUT)
        {
            value = graph.numberB;
            return true;
        }

        return false;
    }

    bool EvaluateAdd(const EntityGraph& graph, float& result)
    {
        const Link* aLink = FindInputLink(graph, ADD_INPUT_A);
        const Link* bLink = FindInputLink(graph, ADD_INPUT_B);

        if (aLink == nullptr || bLink == nullptr)
        {
            return false;
        }

        float a = 0.0f;
        float b = 0.0f;

        if (
            !ReadNumber(graph, aLink->startAttribute, a) ||
            !ReadNumber(graph, bLink->startAttribute, b)
            )
        {
            return false;
        }

        result = a + b;
        return true;
    }

    bool SetPositionConnected(const EntityGraph& graph)
    {
        const Link* link =
            FindInputLink(graph, SET_POSITION_X_INPUT);

        return
            link != nullptr &&
            link->startAttribute == ADD_OUTPUT;
    }

    void DrawNumberNode(
        int entityId,
        int nodeId,
        int outputId,
        const char* title,
        const char* inputLabel,
        float& value
    )
    {
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBar,
            IM_COL32(0, 135, 180, 255)
        );
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBarHovered,
            IM_COL32(0, 170, 220, 255)
        );
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBarSelected,
            IM_COL32(30, 195, 240, 255)
        );

        ImNodes::BeginNode(MakeEntityScopedId(entityId, nodeId));
        ImNodes::BeginNodeTitleBar();
        ImGui::TextUnformatted(title);
        ImNodes::EndNodeTitleBar();

        ImGui::TextDisabled("Value");
        ImGui::SetNextItemWidth(125.0f);
        ImGui::InputFloat(
            inputLabel,
            &value,
            0.0f,
            0.0f,
            "%.2f",
            ImGuiInputTextFlags_AutoSelectAll
        );

        ImNodes::BeginOutputAttribute(
            MakeEntityScopedId(entityId, outputId),
            ImNodesPinShape_CircleFilled
        );
        ImGui::Indent(70.0f);
        ImGui::TextUnformatted("Output");
        ImNodes::EndOutputAttribute();

        ImNodes::EndNode();

        ImNodes::PopColorStyle();
        ImNodes::PopColorStyle();
        ImNodes::PopColorStyle();
    }
}

namespace NodeEditor3D
{
    void Initialize()
    {
        ImNodes::CreateContext();
        ImNodes::StyleColorsDark();

        ImNodesStyle& style = ImNodes::GetStyle();
        style.GridSpacing = 32.0f;
        style.NodeCornerRounding = 10.0f;
        style.NodePadding = ImVec2(12.0f, 10.0f);
        style.LinkThickness = 4.0f;
        style.PinCircleRadius = 6.0f;
        style.PinHoverRadius = 14.0f;

        style.Colors[ImNodesCol_GridBackground] =
            IM_COL32(12, 14, 20, 255);
        style.Colors[ImNodesCol_GridLine] =
            IM_COL32(42, 47, 61, 120);
        style.Colors[ImNodesCol_Link] =
            IM_COL32(190, 80, 255, 255);
        style.Colors[ImNodesCol_LinkHovered] =
            IM_COL32(235, 165, 255, 255);
        style.Colors[ImNodesCol_LinkSelected] =
            IM_COL32(255, 220, 255, 255);
    }

    void Shutdown()
    {
        g_graphs.clear();
        ImNodes::DestroyContext();
    }

    void CreateGraphForEntity(int entityId)
    {
        if (entityId < 0 || g_graphs.find(entityId) != g_graphs.end())
        {
            return;
        }

        EntityGraph graph;
        ResetGraph(graph);
        g_graphs.emplace(entityId, graph);
    }

    void DeleteGraphForEntity(int entityId)
    {
        g_graphs.erase(entityId);

        if (g_lastDrawnEntityId == entityId)
        {
            g_lastDrawnEntityId = -1;
            ImNodes::ClearNodeSelection();
            ImNodes::ClearLinkSelection();
        }
    }

    void ClearAllGraphs()
    {
        g_graphs.clear();
        g_lastDrawnEntityId = -1;
        ImNodes::ClearNodeSelection();
        ImNodes::ClearLinkSelection();
    }

    void ExecuteGraph(
        int entityId,
        float& positionX,
        float& positionY,
        float& positionZ
    )
    {
        (void)positionY;
        (void)positionZ;

        const auto it = g_graphs.find(entityId);

        if (it == g_graphs.end())
        {
            return;
        }

        float result = 0.0f;

        if (
            EvaluateAdd(it->second, result) &&
            SetPositionConnected(it->second)
            )
        {
            positionX = result;
        }
    }

    void DrawEmbedded(
        float width,
        float height,
        int selectedEntityId,
        bool isPlaying,
        float positionX,
        float positionY,
        float positionZ
    )
    {
        if (width <= 1.0f || height <= 1.0f)
        {
            return;
        }

        ImGui::PushID("EmbeddedNodeGraph");

        ImGui::BeginChild(
            "GraphContainer",
            ImVec2(width, height),
            true,
            ImGuiWindowFlags_NoScrollbar
        );

        ImGui::TextUnformatted("ENTITY CONTROL GRAPH");
        ImGui::SameLine();

        if (selectedEntityId < 0)
        {
            ImGui::TextDisabled("Select an entity from Hierarchy.");
            ImGui::EndChild();
            ImGui::PopID();
            return;
        }

        CreateGraphForEntity(selectedEntityId);
        EntityGraph& graph = g_graphs.at(selectedEntityId);

        if (g_lastDrawnEntityId != selectedEntityId)
        {
            g_lastDrawnEntityId = selectedEntityId;
            graph.positionsPending = true;
            ImNodes::ClearNodeSelection();
            ImNodes::ClearLinkSelection();
        }

        ImGui::Text("Entity ID: %d", selectedEntityId);
        ImGui::SameLine();

        ImGui::BeginDisabled(isPlaying);
        if (ImGui::Button("Reset This Graph"))
        {
            ResetGraph(graph);
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::TextDisabled(
            "%s | Position: %.2f, %.2f, %.2f",
            isPlaying ? "PLAY MODE" : "EDIT MODE",
            positionX,
            positionY,
            positionZ
        );

        float addResult = 0.0f;
        const bool addReady = EvaluateAdd(graph, addResult);

        ImGui::Separator();
        ImGui::BeginDisabled(isPlaying);

        ImNodes::BeginNodeEditor();

        DrawNumberNode(
            selectedEntityId,
            NUMBER_A_NODE,
            NUMBER_A_OUTPUT,
            "NUMBER A",
            "##NumberA",
            graph.numberA
        );

        DrawNumberNode(
            selectedEntityId,
            NUMBER_B_NODE,
            NUMBER_B_OUTPUT,
            "NUMBER B",
            "##NumberB",
            graph.numberB
        );

        ImNodes::PushColorStyle(
            ImNodesCol_TitleBar,
            IM_COL32(135, 50, 195, 255)
        );
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBarHovered,
            IM_COL32(170, 70, 230, 255)
        );
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBarSelected,
            IM_COL32(195, 100, 250, 255)
        );

        ImNodes::BeginNode(MakeEntityScopedId(selectedEntityId, ADD_NODE));
        ImNodes::BeginNodeTitleBar();
        ImGui::TextUnformatted("ADD");
        ImNodes::EndNodeTitleBar();

        ImNodes::BeginInputAttribute(MakeEntityScopedId(selectedEntityId, ADD_INPUT_A), ImNodesPinShape_CircleFilled);
        ImGui::TextUnformatted("A");
        ImNodes::EndInputAttribute();

        ImNodes::BeginInputAttribute(MakeEntityScopedId(selectedEntityId, ADD_INPUT_B), ImNodesPinShape_CircleFilled);
        ImGui::TextUnformatted("B");
        ImNodes::EndInputAttribute();

        if (addReady)
        {
            ImGui::Text("Result: %.2f", addResult);
        }
        else
        {
            ImGui::TextDisabled("Waiting for inputs");
        }

        ImNodes::BeginOutputAttribute(MakeEntityScopedId(selectedEntityId, ADD_OUTPUT), ImNodesPinShape_CircleFilled);
        ImGui::Indent(70.0f);
        ImGui::TextUnformatted("Result");
        ImNodes::EndOutputAttribute();
        ImNodes::EndNode();

        ImNodes::PopColorStyle();
        ImNodes::PopColorStyle();
        ImNodes::PopColorStyle();

        ImNodes::PushColorStyle(
            ImNodesCol_TitleBar,
            IM_COL32(35, 175, 125, 255)
        );
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBarHovered,
            IM_COL32(55, 205, 150, 255)
        );
        ImNodes::PushColorStyle(
            ImNodesCol_TitleBarSelected,
            IM_COL32(80, 225, 175, 255)
        );

        ImNodes::BeginNode(MakeEntityScopedId(selectedEntityId, SET_POSITION_X_NODE));
        ImNodes::BeginNodeTitleBar();
        ImGui::TextUnformatted("SET POSITION X");
        ImNodes::EndNodeTitleBar();

        ImNodes::BeginInputAttribute(
            MakeEntityScopedId(selectedEntityId, SET_POSITION_X_INPUT),
            ImNodesPinShape_CircleFilled
        );
        ImGui::TextUnformatted("Value");
        ImNodes::EndInputAttribute();

        if (addReady && SetPositionConnected(graph))
        {
            ImGui::Text("Play value: %.2f", addResult);
        }
        else
        {
            ImGui::TextDisabled("Connect ADD result");
        }

        ImNodes::EndNode();

        ImNodes::PopColorStyle();
        ImNodes::PopColorStyle();
        ImNodes::PopColorStyle();

        for (const Link& link : graph.links)
        {
            ImNodes::Link(
                MakeEntityScopedId(selectedEntityId, link.id),
                MakeEntityScopedId(selectedEntityId, link.startAttribute),
                MakeEntityScopedId(selectedEntityId, link.endAttribute)
            );
        }

        if (graph.positionsPending)
        {
            ImNodes::SetNodeGridSpacePos(MakeEntityScopedId(selectedEntityId, NUMBER_A_NODE), ImVec2(25.0f, 25.0f));
            ImNodes::SetNodeGridSpacePos(MakeEntityScopedId(selectedEntityId, NUMBER_B_NODE), ImVec2(25.0f, 180.0f));
            ImNodes::SetNodeGridSpacePos(MakeEntityScopedId(selectedEntityId, ADD_NODE), ImVec2(270.0f, 85.0f));
            ImNodes::SetNodeGridSpacePos(MakeEntityScopedId(selectedEntityId, SET_POSITION_X_NODE), ImVec2(500.0f, 100.0f));
            graph.positionsPending = false;
        }

        ImNodes::MiniMap(0.14f, ImNodesMiniMapLocation_BottomRight);
        ImNodes::EndNodeEditor();

        int startAttribute = 0;
        int endAttribute = 0;

        if (ImNodes::IsLinkCreated(&startAttribute, &endAttribute))
        {
            startAttribute = ToLocalId(selectedEntityId, startAttribute);
            endAttribute = ToLocalId(selectedEntityId, endAttribute);

            if (IsInput(startAttribute) && IsOutput(endAttribute))
            {
                std::swap(startAttribute, endAttribute);
            }

            AddLink(graph, startAttribute, endAttribute);
        }

        int destroyedLinkId = 0;
        if (ImNodes::IsLinkDestroyed(&destroyedLinkId))
        {
            destroyedLinkId = ToLocalId(selectedEntityId, destroyedLinkId);
            DeleteLink(graph, destroyedLinkId);
        }

        ImGui::EndDisabled();
        ImGui::EndChild();
        ImGui::PopID();
    }

    void Draw(
        float positionX,
        float positionY,
        float width,
        float height,
        int selectedEntityId,
        bool isPlaying,
        float entityPositionX,
        float entityPositionY,
        float entityPositionZ
    )
    {
        if (width <= 1.0f || height <= 1.0f)
        {
            return;
        }

        ImGui::SetNextWindowPos(
            ImVec2(positionX, positionY),
            ImGuiCond_Always
        );

        ImGui::SetNextWindowSize(
            ImVec2(width, height),
            ImGuiCond_Always
        );

        ImGui::PushStyleVar(
            ImGuiStyleVar_WindowPadding,
            ImVec2(8.0f, 8.0f)
        );

        const ImGuiWindowFlags windowFlags =
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse;

        if (ImGui::Begin(
            "Node Graph",
            nullptr,
            windowFlags
        ))
        {
            const ImVec2 availableSize =
                ImGui::GetContentRegionAvail();

            DrawEmbedded(
                availableSize.x,
                availableSize.y,
                selectedEntityId,
                isPlaying,
                entityPositionX,
                entityPositionY,
                entityPositionZ
            );
        }

        ImGui::End();
        ImGui::PopStyleVar();
    }
}
