#pragma once
#include "raylib.h"

struct RscData;

class Slider
{
    private:
        Rectangle bounds;

        int value;
        int minValue;
        int maxValue;

        bool dragging = false;

        const char* label;
        Font font;

    public:
        Slider() = default;
        Slider(
            Rectangle bounds,
            const char* label,
            Font font,
            int minValue,
            int maxValue,
            int initialValue
        );

        void Update();
        void Draw();

        int GetValue() const;
        void SetValue(int newValue);
};