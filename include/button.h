#pragma once
#include <raylib.h>


class RecButton
{
    private:
        Rectangle bounds;
        Texture2D normal;
        Texture2D hovered;
        bool hover = false;

    public:
        RecButton() = default;
        RecButton( //constructor
            Rectangle bounds,
            Texture2D normal,
            Texture2D hovered
        );

        void IsHovered();
        void Draw();
        bool IsClicked();
};

class CirButton
{
    private:
        Vector2 center;
        float radius;
        Texture2D normal;
        Texture2D hovered;
        bool hover = false;

    public:
        CirButton() = default;
        CirButton( //constructor
            Vector2 center,
            float radius,
            Texture2D normal,
            Texture2D hovered
        );

        void IsHovered();
        void Draw();
        bool IsClicked();
};
