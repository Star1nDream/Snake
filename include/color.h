#pragma once
#include <array>
#include "raylib.h"

//GreyScale
constexpr std::array<Color, 7> Grey = {{
    {21, 23, 27, 255},
    {41, 45, 51, 255},
    {65, 71, 80, 255},
    {98, 106, 116, 255},
    {146, 153, 161, 255},
    {194, 198, 204, 255},
    {236, 237, 239, 255}
}};

//realm themed color
constexpr std::array<Color, 3> Red = {{
    {135, 59, 70, 255},
    {217, 87, 87, 255},
    {240, 138, 125, 255}
}};
constexpr std::array<Color, 3> Yellow = {{
    {128, 106, 54, 255},
    {216, 182, 83, 255},
    {240, 217, 135, 255}
}};
constexpr std::array<Color, 3> Green = {{
    {60, 112, 88, 255},
    {111, 167, 123, 255},
    {165, 208, 160, 255}
}};
constexpr std::array<Color, 3> Blue = {{
    {60, 88, 127, 255},
    {102, 143, 197, 255},
    {154, 188, 228, 255}
}};
constexpr std::array<Color, 3> Purplr = {{
    {96, 75, 130, 255},
    {152, 120, 185, 255},
    {193, 164, 218, 255}
}};