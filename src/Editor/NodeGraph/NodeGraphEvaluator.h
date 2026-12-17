//
// Created by Andrew Graser on 12/3/2026.
//


#pragma once
#include "NodeGraph.h"

namespace TungstenEditor::NodeGraphEvaluator
{
    std::vector<Tungsten::UUID> GenerateExecutionOrder(const NodeGraph& graph);

    void Evaluate(const NodeGraph& graph);
}
