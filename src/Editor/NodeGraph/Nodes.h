//
// Created by Andrew Graser on 11/27/2026.
//


#pragma once
#include <string>
#include <variant>
#include <vector>

#include "imgui.h"
#include "Tungsten.h"
#include "Editor/Generator/TerrainTypes.h"


namespace TungstenEditor
{
    using NodeValues = std::variant<
        float,
        int,
        bool,
        glm::vec2,
        glm::vec3,
        Tungsten::HeightMap
    >;

    enum class NodeType
    {
        Noise,


        Output,

        None
    };

    enum class PinDataType
    {
        Float,
        Integer,
        Boolean,

        HeightMap,
        Float2,
        Float3,

        None
    };

    enum class PinDirection
    {
        IN,
        OUT,

        None
    };

    enum class PinKind
    {
        Data,
        Parameter
    };

    struct Pin
    {
        Tungsten::UUID ID;
        Tungsten::UUID NodeID;

        std::string Name;

        ImVec2 Position;

        PinDirection Direction;
        PinKind Kind;
        PinDataType Type;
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

        void AddPin(const Pin& pin)
        {
            switch (pin.Direction)
            {
                case PinDirection::IN:
                    Inputs.emplace_back(pin); break;
                case PinDirection::OUT:
                    Outputs.emplace_back(pin); break;




                case PinDirection::None:
                    break;
            }
        }

        virtual void DrawContent() {}
        virtual void Evaluate() {}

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
        {
            AddPin({
                .ID = Tungsten::UUID(),
                .NodeID = ID,
                .Name = "Frequency",
                .Position = ImVec2(0, 0),
                .Direction = PinDirection::IN,
                .Kind = PinKind::Parameter,
                .Type = PinDataType::Float});


            AddPin({
                .ID = Tungsten::UUID(),
                .NodeID = ID,
                .Name = "Octaves",
                .Position = ImVec2(0, 0),
                .Direction = PinDirection::IN,
                .Kind = PinKind::Parameter,
                .Type = PinDataType::Integer
                });

            AddPin({
               .ID = Tungsten::UUID(),
               .NodeID = ID,
               .Name = "HeightMap",
               .Position = ImVec2(0,0),
               .Direction = PinDirection::OUT,
               .Kind = PinKind::Data,
               .Type = PinDataType::HeightMap
            });
        }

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

        void Evaluate() override
        {
            
        }
    };


    struct OutputNode : BaseNode
    {
        OutputNode(std::string name,
        ImVec2 position,
        ImVec2 size,
        NodeType type
    )
        : BaseNode(std::move(name), position, size, type)
        {
            AddPin({
               .ID = Tungsten::UUID(),
               .NodeID = ID,
               .Name = "HeightMap",
               .Position = ImVec2(0,0),
               .Direction = PinDirection::IN,
               .Kind = PinKind::Data,
               .Type = PinDataType::HeightMap
            });
        }


        void DrawContent() override
        {

        }

        void Evaluate() override
        {

        }
    };

}
