#include <cmath>
#include <algorithm>
#include "color.h"
#include "RSCManager.h"
#include "slider.h"

Slider::Slider(
    Rectangle bounds,
    const char* label,
    Font font,
    int minValue,
    int maxValue,
    int initialValue
)
{
    this->bounds = bounds;
    this->label = label;
    this->font=font;
    this->minValue = minValue;
    this->maxValue = maxValue;
    value = std::clamp(initialValue, minValue, maxValue);
}

void Slider::Update()
{
    Vector2 mouse = GetMousePosition();

    Rectangle hitbox = {
        bounds.x - 10,
        bounds.y - 15,
        bounds.width + 20,
        bounds.height + 30
    };

    if (
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(mouse, hitbox)
    )
    {
        dragging = true;
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        dragging = false;
    }

    if (dragging)
    {
        float ratio = (mouse.x - bounds.x) / bounds.width;

        ratio = std::clamp(ratio, 0.0f, 1.0f);

        value = minValue + (int)roundf(
            ratio * (maxValue - minValue)
        );
    }
}

void Slider::Draw()
{
    float ratio =
        (float)(value - minValue) / (maxValue - minValue);

    float knobX = bounds.x + ratio * bounds.width;

    // Option title
    DrawTextEx(
        font,
        label,
        {bounds.x, bounds.y - 35},
        20,
        1,
        Grey[5]
    );

    // Pole
    DrawRectangleRec(bounds, Grey[3]);

    // Knob
    DrawCircle(
        (int)knobX,
        (int)(bounds.y + bounds.height / 2),
        10,
        Grey[5]
    );

    // Value
    DrawTextEx(
        font,
        TextFormat("%d", value),
        {bounds.x + bounds.width - 20, bounds.y - 35},
        20,
        0.5,
        Grey[5]
    );
}

int Slider::GetValue() const //for extern to call
{
    return value;
}

void Slider::SetValue(int newValue)
{
    value = std::clamp(newValue, minValue, maxValue);
}