#include "raylib.h"
#include "menu.h"
#include "RSCManager.h"
#include <math.h>
#include "color.h"


Rectangle startBounds = { 360, 400, 240, 72 };

//main menu
bool MenuUpdate()// detect if player clicked start button in main menu
{
    Vector2 mouse = GetMousePosition();

    bool hover = CheckCollisionPointRec(mouse, startBounds);

    if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return true;
    }

    return false;
}
void MenuDraw()
{
    Vector2 mouse = GetMousePosition();

    bool hover = CheckCollisionPointRec(mouse, startBounds);

    DrawTexture(
        startbt[hover ? 1 : 0],
        startBounds.x,
        startBounds.y,
        WHITE
    );
}

//arena setting
static int arenaWidth = 10;
static int arenaHeight = 10;

static Rectangle widthSlider = { 350, 260, 260, 12 };
static Rectangle heightSlider = { 350, 340, 260, 12 };
static Rectangle confirmButton = { 360, 400, 240, 72 };

static bool draggingWidth = false;
static bool draggingHeight = false;

int GetArenaWidth()
{
    return arenaWidth;
}

int GetArenaHeight()
{
    return arenaHeight;
}

static void UpdateSlider(//obj for slider (?
    Rectangle bounds,
    int& value,
    bool& dragging
)
{
    Vector2 mouse = GetMousePosition();

    Rectangle hitbox = {
        bounds.x - 10,
        bounds.y - 15,
        bounds.width + 20,
        bounds.height + 30
    };

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(mouse, hitbox))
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

        ratio = fmaxf(0.0f, fminf(ratio, 1.0f));
        value = 5 + (int)roundf(ratio * 15);
    }
}

bool ArenaSetupUpdate()
{
    UpdateSlider(widthSlider, arenaWidth, draggingWidth);
    UpdateSlider(heightSlider, arenaHeight, draggingHeight);

    Vector2 mouse = GetMousePosition();

    bool hover = CheckCollisionPointRec(mouse, confirmButton);

    if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return true;
    }

    return false;
}

static void DrawSlider
(
    Rectangle bounds,
    int value,
    const char* label
)
{
    float ratio = (value - 5) / 15.0f;

    float knobX = bounds.x + ratio * bounds.width;

    DrawTextEx(
        pixeloid,
        label, 
        {bounds.x, bounds.y - 35}, 
        20, 
        1,
        WHITE);

    DrawRectangleRec(bounds, GRAY);

    DrawCircle(
        (int)knobX,
        (int)(bounds.y + bounds.height / 2),
        10,
        WHITE
    );

    DrawTextEx(
        pixeloid,
        TextFormat("%d", value),
        {bounds.x + bounds.width-20,
        bounds.y - 35},
        20,
        0.5,
        WHITE
    );
}

void ArenaSetupDraw()
{
    // Interface background
    DrawRectangle(250, 120, 460, 400, Fade(BLACK, 0.85f));
    DrawRectangleLines(250, 120, 460, 400, WHITE);
    DrawTextEx(
        pixeloid,
        "ARENA CONFIGURATION",
        { 340, 155 },
        28,
        1,
        WHITE
    );

    DrawSlider(widthSlider, arenaWidth, "Width");
    DrawSlider(heightSlider, arenaHeight, "Height");

    Vector2 mouse = GetMousePosition();

    bool hover = CheckCollisionPointRec(mouse, confirmButton);

    DrawTexture(
        startbt[hover ? 1 : 0],
        (int)confirmButton.x,
        (int)confirmButton.y,
        WHITE
    );
}

//in game overlaty
void OverlayDraw()
{
    DrawRectangle(16, 16, 4, 508, Grey[1]);
    DrawRectangle(220, 16, 4, 508, Grey[1]);
    DrawRectangle(16, 16, 208, 4, Grey[1]);
    DrawRectangle(16, 520, 208, 4, Grey[1]);

    DrawRectangle(736, 16, 4, 508, Grey[1]);
    DrawRectangle(940, 16, 4, 508, Grey[1]);
    DrawRectangle(736, 16, 208, 4, Grey[1]);
    DrawRectangle(736, 520, 208, 4, Grey[1]);
}


