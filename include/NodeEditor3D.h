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
    );
}