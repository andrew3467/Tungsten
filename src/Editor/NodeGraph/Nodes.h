//
// Created by Andrew Graser on 11/27/2026.
//


#pragma once
#include <string>
#include <vector>

#include "imgui.h"
#include "Tungsten.h"


namespace TungstenEditor
{
    enum class NodeType
    {
        Noise,


        None
    };

    enum class PinType
    {
        Float,
        Integer,
        Boolean,

        HeightMap,
        Float2,
        Float3,

        None
    };

    struct Pin
    {
        Tungsten::UUID ID;
        std::string Name;

        PinType Type;
    };

    struct Connection
    {
        Tungsten::UUID ID;

        Tungsten::UUID StartPin;
        Tungsten::UUID EndPin;
    };

    struct BaseNode
    {
        Tungsten::UUID ID;

        std::string Name;

        ImVec2 Position;
        ImVec2 Size;

        std::vector<Pin> Inputs;
        std::vector<Pin> Outputs;

        NodeType Type;

        BaseNode(
        std::string name,
        ImVec2 position,
        ImVec2 size,
        NodeType type
    )
        : Name(std::move(name)),
          Position(position),
          Size(size),
          Type(type)
        {}

        virtual void DrawContent() {}
        virtual ~BaseNode() = default;
    };

    struct NoiseSettings
    {
        int Seed = 0;
        float Frequency = 0.01f;
        float Persistence = 0.5f;
        int Octaves = 4;
    };

    struct NoiseSettingsNode : BaseNode
    {
        NoiseSettingsNode(std::string name,
        ImVec2 position,
        ImVec2 size,
        NodeType type
    )
        : BaseNode(std::move(name), position, size, type)
        {}

        NoiseSettings NoiseSettings;


        void DrawContent() override
        {
            ImGui::DragFloat(
                       "Frequency",
                       &NoiseSettings.Frequency,
                       0.001f
                   );

            ImGui::SliderInt(
                "Octaves",
                &NoiseSettings.Octaves,
                1,
                12
            );
        }
    };

}
