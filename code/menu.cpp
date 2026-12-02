#include "raylib.h"
#include "menu.h"
#include "RSCManager.h"
#include <math.h>
#include "color.h"
#include "button.h"

//buttonsssss
RecButton start_bt, ArnSt_bt;
CirButton apple_bt;

void UIInnit()
{
    start_bt = RecButton(
        { 360, 400, 240, 72 },
        start_img[0],
        start_img[1]
    );
    ArnSt_bt = RecButton(
        { 360, 400, 240, 72 },
        start_img[0],
        start_img[1]
    );
    apple_bt = CirButton(
        {480, 270},
        50,
        apple_big_img,
        apple_big_img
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

static void UpdateSlider( //obj for slider (kind of)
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

    return ArnSt_bt.IsClicked();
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

    DrawTextEx( // option title
        pixeloid,
        label, 
        {bounds.x, bounds.y - 35}, 
        20, 
        1,
        Grey[5]);

    DrawRectangleRec(bounds, Grey[3]); //pole

    DrawCircle( //dot
        (int)knobX,
        (int)(bounds.y + bounds.height / 2),
        10,
        Grey[5]
    );

    DrawTextEx( // w&h number
        pixeloid,
        TextFormat("%d", value),
        {bounds.x + bounds.width-20,
        bounds.y - 35},
        20,
        0.5,
        Grey[5]
    );
}

void ArenaSetupDraw()
{
    // Interface background
    DrawRectangle(250, 120, 460, 400, Grey[1]); //background
    DrawRectangleLinesEx({250, 120, 460, 400}, 2, Grey[3]); // outline
    DrawTextEx( //title
        pixeloid,
        "ARENA CONFIGURATION",
        { 340, 155 },
        28,
        1,
        Grey[5]
    );

    DrawSlider(widthSlider, arenaWidth, "Width");
    DrawSlider(heightSlider, arenaHeight, "Height");
    ArnSt_bt.Draw();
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


