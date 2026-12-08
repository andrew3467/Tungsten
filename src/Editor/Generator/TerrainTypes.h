//
// Created by Andrew Graser on 12/3/2026.
//


#pragma once
#include <cstdint>
#include <vector>


namespace Tungsten
{
    struct HeightMap
    {
        uint32_t Width;
        uint32_t Height;

        std::vector<std::vector<float>> Values;
    };
}
