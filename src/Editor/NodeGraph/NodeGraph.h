//
// Created by Andrew Graser on 11/27/2026.
//


#pragma once
#include "Nodes.h"


namespace TungstenEditor
{
    class NodeGraph
    {
        struct NodeEditorState
        {
            Tungsten::UUID SelectedNode = -1;

            bool IsDraggingNode = false;
            bool IsPanning = false;

            ImVec2 DragStart {};
            ImVec2 DragOffset {};
            ImVec2 LastMousePosition {};

        } mEditorState;

    public:
        NodeGraph();

        void Update();

        void DrawNodes();
        void DrawNode(const std::unique_ptr<BaseNode>& node, ImDrawList* drawList, ImVec2 canvasPos);


    private:
        Pin* GetPinFromID(Tungsten::UUID id);

        void DrawNodeConnection(const Connection &connection, ImDrawList* drawList);

        static ImVec2 GraphToScreen(ImVec2 graphPos, ImVec2 canvasPos, ImVec2 canvasOffset, float zoom);
        static ImVec2 ScreenToGraph(ImVec2 screenPos, ImVec2 canvasPos, ImVec2 canvasOffset, float zoom);

        static bool IsMouseOverNode(const BaseNode& node, ImVec2& mousePos);

    private:
        std::vector<std::unique_ptr<BaseNode>> mNodes;
        float mZoom = 0.75f;

        ImVec2 mCanvasOffset {0,0};
    };
}
