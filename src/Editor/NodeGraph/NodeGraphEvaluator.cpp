//
// Created by Andrew Graser on 12/3/2026.
//

#include "NodeGraphEvaluator.h"


using namespace TungstenEditor;

std::vector<Tungsten::UUID> NodeGraphEvaluator::GenerateExecutionOrder(const NodeGraph& graph)
{
    std::vector<Tungsten::UUID> executionOrder;
    std::queue<Tungsten::UUID> readyQueue;
    std::unordered_map<Tungsten::UUID, int> inDegree;

    auto& nodes = graph.GetNodes();
    auto& nodeConnections = graph.GetConnections();

    for (auto& node : nodes)
    {
        inDegree[node->ID] = 0;
    }

    //Count node dependents
    for (auto& connection : nodeConnections)
    {
        auto receivingNode = graph.GetNodeFromPin(connection.EndPin)->ID;

        inDegree[receivingNode]++;
    }

    //Init queue with nodes at beginning of tree, 0 dependents
    for (auto& node : nodes)
    {
        if (inDegree[node->ID] == 0)
        {
            readyQueue.push(node->ID);
        }
    }

    while (!readyQueue.empty())
    {
        // 1. Get the next ready node.
        const auto activeNode = readyQueue.front();
        readyQueue.pop();

        // 2. Add it to execution order.
        executionOrder.push_back(activeNode);

        // 3. Find every node that depends on it.
        // 4. Reduce those nodes' dependency counts.
        for (const auto& connection : nodeConnections)
        {
            if (graph.GetNodeFromPin(connection.StartPin)->ID != activeNode) continue;

            const auto receivingNode = graph.GetNodeFromPin(connection.EndPin)->ID;
            inDegree[receivingNode]--;

            // 5. If a dependency count reaches zero,
            //    add that node to the queue.
            if (inDegree[receivingNode] == 0)
            {
                readyQueue.push(receivingNode);
            }
        }
    }


    if (executionOrder.size() != nodes.size())
    {
        TUNGSTEN_ERROR("Graph contains a dependency cycle!");
    }

    return executionOrder;
}

void NodeGraphEvaluator::Evaluate(const NodeGraph& graph)
{
    const auto evaluationOrder = GenerateExecutionOrder(graph);

    for (auto& curNodeID : evaluationOrder)
    {
        const auto& node = graph.GetNodeFromID(curNodeID);

        
    }
}
