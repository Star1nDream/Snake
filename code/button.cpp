#include "Button.h"
#include <math.h>
#include <raylib.h>


// RecButton//////////////////////////////////////////////////////////////////////////////////////////////
RecButton::RecButton( //surprise! it's OOP
    Rectangle bounds, //somehow still learning class in big '26
    Texture2D normal,
    Texture2D hovered
)
{
    this->bounds = bounds;
    this->normal = normal;
    this->hovered = hovered;
}
void RecButton::IsHovered()
{
    Vector2 mouse = GetMousePosition();

    hover = CheckCollisionPointRec(mouse, bounds);
}
void RecButton::Draw()
{
    this -> IsHovered();
    DrawTexture(
        hover ? hovered :normal,
        bounds.x,
        bounds.y,
        WHITE
    ); 
}
bool RecButton::IsClicked()
{ 
    this -> IsHovered();
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// CirButton//////////////////////////////////////////////////////////////////////////////////////////////
CirButton::CirButton(
    Vector2 center,
    float radius,
    Texture2D normal,
    Texture2D hovered
)
{
    this->center = center;
    this -> radius = radius;
    this->normal = normal;
    this->hovered = hovered;
}
void CirButton::IsHovered()
{
    Vector2 mouse = GetMousePosition();

    hover = CheckCollisionPointCircle(
        GetMousePosition(),
        center,
        radius
    );
}
void CirButton::Draw()
{
    this -> IsHovered();
    DrawTexturePro(
        hover ? hovered :normal,
        { 0, 0, (float)normal.width, (float)normal.height }, //lol I actually dont konw what this does
        { center.x - radius, center.y - radius,
          radius * 2, radius * 2 },
        { 0, 0 },
        0,
        WHITE
    );
}
bool CirButton::IsClicked()
{
    this -> IsHovered();
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

