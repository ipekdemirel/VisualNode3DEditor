#pragma once

namespace NodeEditor3D
{
    void Initialize();
    void Shutdown();

    void CreateGraphForEntity(int entityId);
    void DeleteGraphForEntity(int entityId);
    void ClearAllGraphs();

    void ExecuteGraph(
        int entityId,
        float& positionX,
        float& positionY,
        float& positionZ
    );

    void DrawEmbedded(
        float width,
        float height,
        int selectedEntityId,
        bool isPlaying,
        float positionX,
        float positionY,
        float positionZ
    );
}