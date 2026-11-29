//
// Created by Andrew Graser on 11/27/2026.
//

#include "NodeGraph.h"

namespace TungstenEditor
{
    NodeGraph::NodeGraph()
    {
        mNodes.push_back(std::make_unique<NoiseSettingsNode>("Terrain Noise",
            ImVec2(200, 200),
            ImVec2(220, 150),
            NodeType::Noise));
    }

    void NodeGraph::Update()
    {
        if (!ImGui::IsWindowHovered()) return;

        ImVec2 canvasPos = ImGui::GetCursorScreenPos();
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        {
            ImVec2 delta = ImGui::GetIO().MouseDelta;

            mCanvasOffset.x += delta.x / mZoom;
            mCanvasOffset.y += delta.y / mZoom;
        }

        float scroll = ImGui::GetIO().MouseWheel;

        if (scroll != 0.0f)
        {
            ImVec2 mousePos = ImGui::GetIO().MousePos;

            ImVec2 graphPos = {
                (mousePos.x - canvasPos.x) / mZoom - mCanvasOffset.x,
                (mousePos.y - canvasPos.y) / mZoom - mCanvasOffset.y
            };

            float newZoom = std::clamp(
                mZoom + scroll * 0.1f,
                0.2f,
                3.0f
            );

            mZoom = newZoom;

            mCanvasOffset = {
                (mousePos.x - canvasPos.x) / mZoom - graphPos.x,
                (mousePos.y - canvasPos.y) / mZoom - graphPos.y
            };
        }
    }

    void NodeGraph::DrawNodes()
    {
        ImDrawList* drawList = ImGui::GetWindowDrawList();

        ImVec2 canvasPos = ImGui::GetCursorScreenPos();
        ImVec2 canvasSize = ImGui::GetContentRegionAvail();

        drawList->AddRectFilled(
        canvasPos,
        ImVec2(
            canvasPos.x + canvasSize.x,
            canvasPos.y + canvasSize.y
        ),
        IM_COL32(35, 35, 35, 255)
    );

        drawList->PushClipRect(
            canvasPos,
            ImVec2(
                canvasPos.x + canvasSize.x,
                canvasPos.y + canvasSize.y
            ),
            true
        );

        //Draw each node
        for (auto& node : mNodes)
        {
            DrawNode(node, drawList);

            if (node->ID == mEditorState.SelectedNode)
                TUNGSTEN_INFO("Selected Node: {0}",static_cast<uint32_t>( mEditorState.SelectedNode));
        }

        drawList->PopClipRect();
    }

    void NodeGraph::DrawNode(const std::unique_ptr<BaseNode>& node, ImDrawList* drawList)
    {
        ImVec2 canvasPos = ImGui::GetCursorScreenPos();
        ImVec2 screenPos = GraphToScreen(node->Position, canvasPos, mCanvasOffset, mZoom);
        ImVec2 screenSize(node->Size.x * mZoom, node->Size.y * mZoom);


        drawList->AddRectFilled(
        screenPos,
        ImVec2(
            screenPos.x + screenSize.x,
            screenPos.y + screenSize.y
        ),
        IM_COL32(55, 55, 55, 255),
    6.0f
        );

        drawList->AddText(
            ImGui::GetFont(),
            18.0f * mZoom,
            ImVec2(
                screenPos.x + 10.0f,
                screenPos.y + 10.0f
            ),
            IM_COL32(255, 255, 255, 255),
            node->Name.c_str()
        );


        ImGui::SetCursorScreenPos(screenPos);
        ImGui::InvisibleButton(
                "NodeHeader",
                screenSize
            );

        //Node Selection
        if (ImGui::IsItemClicked())
            mEditorState.SelectedNode = node->ID;

        //Node Dragging
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        {

        }

        ImGui::SetCursorScreenPos({
            screenPos.x + 10.0f * mZoom,
            screenPos.y + 35.0f * mZoom
        });

        ImGui::PushID(node->ID);
        ImGui::BeginChild(
            "NodeContent",
            ImVec2(
                    screenSize.x - 20.0f * mZoom,
                    screenSize.y - 45.0f * mZoom
                ),
                ImGuiChildFlags_None,
                ImGuiWindowFlags_NoBackground
        );
        
        node->DrawContent();

        ImGui::EndChild();
        ImGui::PopID();
    }

    ImVec2 NodeGraph::GraphToScreen(ImVec2 graphPos, ImVec2 canvasPos, ImVec2 canvasOffset, float zoom)
    {
        return {
          canvasPos.x + (graphPos.x + canvasOffset.x) * zoom,
          canvasPos.y + (graphPos.y + canvasOffset.y) * zoom
        };
    }

    ImVec2 NodeGraph::ScreenToGraph(ImVec2 screenPos, ImVec2 canvasPos, ImVec2 canvasOffset, float zoom)
    {
        return {
            (screenPos.x - canvasPos.x) / zoom - canvasPos.x,
            (screenPos.y - canvasPos.y) / zoom - canvasPos.y
        };
    }

    bool NodeGraph::IsMouseOverNode(const BaseNode &node, ImVec2 &mousePos)
    {
        return mousePos.x >= node.Position.x &&
               mousePos.x <= node.Position.x + node.Size.x &&
               mousePos.y >= node.Position.y &&
               mousePos.y <= node.Position.y + node.Size.y;
    }
}
