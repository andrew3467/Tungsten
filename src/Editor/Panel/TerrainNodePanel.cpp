//
// Created by Andrew Graser on 11/26/2026.
//

#include "TerrainNodePanel.h"

#include "imgui.h"
#include "Editor/NodeGraph/NodeGraphEvaluator.h"

using namespace TungstenEditor;

TerrainNodePanel::TerrainNodePanel()
{

}

void TerrainNodePanel::OnRender()
{
    ImGui::Begin(GetName().c_str());

    mNodeGraph.Update();
    mNodeGraph.DrawNodes();

    ImGui::End();
}

void TerrainNodePanel::OnUpdate()
{
    NodeGraphEvaluator::GenerateExecutionOrder(mNodeGraph);
}

std::string TerrainNodePanel::GetName() const
{
    return "Terrain Node Editor";
}
