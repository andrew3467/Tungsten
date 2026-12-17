//
// Created by Andrew Graser on 11/27/2026.
//

#include "NodeGraph.h"

#include "NodeGraphEvaluator.h"

namespace TungstenEditor
{

    NodeGraph::NodeGraph()
    {
        mNodes.push_back(std::make_unique<NoiseSettingsNode>("Terrain Noise",
            ImVec2(200, 200),
            ImVec2(220, 150),
            NodeType::Noise));

        mNodes.push_back(std::make_unique<OutputNode>("Final Result",
            ImVec2(600, 200),
            ImVec2(220, 150),
            NodeType::Output));


        AddNodeConnection(mNodes[0]->Outputs[0], mNodes[1]->Inputs[0]);
    }

    void NodeGraph::Update()
    {
        if (!ImGui::IsWindowHovered()) return;

        ImVec2 canvasPos = ImGui::GetCursorScreenPos();
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Left) && !mEditorState.IsDraggingNode)
        {
            ImVec2 delta = ImGui::GetIO().MouseDelta;

            mCanvasOffset.x += delta.x / mZoom;
            mCanvasOffset.y += delta.y / mZoom;

            mEditorState.IsPanning = true;
            mEditorState.LastMousePosition = GraphToScreen(ImGui::GetMousePos(), canvasPos, mCanvasOffset, mZoom);
        }
        else
        {
            mEditorState.IsDraggingNode = false;
            mEditorState.IsPanning = false;
            mEditorState.LastMousePosition = ImVec2(0,0);
            mEditorState.DragStart = ImVec2(0,0);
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
            DrawNode(node, drawList, canvasPos);
        }

        for (auto& connection : mNodeConnections)
            DrawNodeConnection(connection, drawList);

        drawList->PopClipRect();
    }

    void NodeGraph::DrawNode(const std::unique_ptr<BaseNode>& node, ImDrawList* drawList, ImVec2 canvasPos)
    {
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

        //Draw node I/O pins
        const float pinSpacing = 25.0f * mZoom;
        const float pinStartY = screenPos.y + 45.0f * mZoom;
        constexpr float PIN_SIZE = 5.0f;

        float fontSize = 18.0f * mZoom;

        for (int i = 0; i < node->Inputs.size(); i++)
        {
            if (node->Inputs[i].Kind != PinKind::Data) continue;

            ImVec2 pinPos = {
                screenPos.x,
                pinStartY + i * pinSpacing
            };
            node->Inputs[i].Position = pinPos;

            drawList->AddCircleFilled(
                pinPos,
                PIN_SIZE,
                IM_COL32(0, 0, 255, 255)
            );

            ImVec2 textSize = ImGui::GetFont()->CalcTextSizeA(
                fontSize,
                FLT_MAX,
                0.0f,
            node->Inputs[i].Name.c_str()
            );

            drawList->AddText(
            ImGui::GetFont(),
            fontSize,
            ImVec2(
                pinPos.x - textSize.x - 5.0f,
                pinPos.y - textSize.y / 2.0f - 10.0f
            ),
            IM_COL32(255, 255, 255, 255),
            node->Inputs[i].Name.c_str()
            );
        }

        for (int i = 0; i < node->Outputs.size(); i++)
        {
            if (node->Outputs[i].Kind != PinKind::Data) continue;

            ImVec2 pinPos = {
                screenPos.x + screenSize.x,
                pinStartY + i * pinSpacing
            };
            node->Outputs[i].Position = pinPos;

            drawList->AddCircleFilled(
                            pinPos,
                            PIN_SIZE,
                            IM_COL32(0, 255, 0, 255)
                        );

            ImVec2 textSize = ImGui::GetFont()->CalcTextSizeA(
                fontSize,
                FLT_MAX,
                0.0f,
            node->Outputs[i].Name.c_str()
            );

            drawList->AddText(
            ImGui::GetFont(),
            fontSize,
            ImVec2(
                pinPos.x + textSize.x / 2.0f - 20.0f,
                pinPos.y - textSize.y / 2.0f - 10.0f
            ),
            IM_COL32(255, 255, 255, 255),
            node->Outputs[i].Name.c_str()
            );
        }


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
            //Set drag state
            if (mEditorState.SelectedNode == node->ID && !mEditorState.IsPanning)
            {
                if (!mEditorState.IsDraggingNode)
                {
                    mEditorState.DragStart = ScreenToGraph(ImGui::GetMousePos(), canvasPos, mCanvasOffset, mZoom);
                    mEditorState.LastMousePosition = mEditorState.DragStart;
                    mEditorState.IsDraggingNode = true;
                }

                ImVec2 curMousePos = ScreenToGraph(ImGui::GetMousePos(), canvasPos, mCanvasOffset, mZoom);
                ImVec2 moveDelta = {
                    curMousePos.x - mEditorState.LastMousePosition.x,
                    curMousePos.y - mEditorState.LastMousePosition.y
                };

                node->Position.x += moveDelta.x;
                node->Position.y += moveDelta.y;

                mEditorState.LastMousePosition = curMousePos;
            }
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

    Pin* NodeGraph::GetPinFromID(const Tungsten::UUID id) const
    {
        for (auto& node : mNodes)
        {
            for (auto& pin : node->Inputs)
            {
                if (pin.ID == id) return &pin;
            }

            for (auto& pin : node->Outputs)
            {
                if (pin.ID == id) return &pin;
            }
        }

        return nullptr;
    }

    BaseNode* NodeGraph::GetNodeFromID(Tungsten::UUID uuid) const
    {
        for (auto& node : mNodes)
        {
            if (node->ID == uuid) return node.get();
        }

        TUNGSTEN_ERROR("TUNGSTEN::EDITOR: Attempted to fetch node from invalid ID");
        return nullptr;
    }

    BaseNode* NodeGraph::GetNodeFromPin(Tungsten::UUID pinID) const
    {
        Pin* pin = GetPinFromID(pinID);
        if (!pin)
        {
            TUNGSTEN_ERROR("TUNGSTEN::EDITOR: Attempted to fetch pin from invalid ID");
            return nullptr;
        }

        return GetNodeFromID(pin->NodeID);
    }

    void NodeGraph::AddNodeConnection(const Pin &start, const Pin &end)
    {
        Connection connection;
        connection.StartPin = start.ID;
        connection.EndPin = end.ID;
        mNodeConnections.push_back(connection);
    }

    void NodeGraph::DrawNodeConnection(const Connection &connection, ImDrawList* drawList) const
    {
        const ImVec2 startPos = GetPinFromID(connection.StartPin)->Position;
        const ImVec2 endPos = GetPinFromID(connection.EndPin)->Position;

        drawList->AddBezierCubic(
            startPos,
            ImVec2(
                startPos.x + 100.0f,
                startPos.y
            ),
            ImVec2(
                endPos.x - 100.0f,
                endPos.y
            ),
            endPos,
            IM_COL32(0, 255, 255, 255),
            2.0f
        );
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
            (screenPos.x - canvasPos.x) / zoom - canvasOffset.x,
            (screenPos.y - canvasPos.y) / zoom - canvasOffset.y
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
