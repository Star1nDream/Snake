#include "raylib.h"
#include "menu.h"
#include "data.h"
#include <math.h>
#include "color.h"
#include "button.h"

//buttonsssss
/*RecButton start_bt, ArnSt_bt;
CirButton apple_bt;*/

void UIInnit(Data* data)
{
    data->menu.start_bt = RecButton(
        { 360, 400, 240, 72 },
        data->rsc.start_img[0],
        data->rsc.start_img[1]
    );
    data->menu.ArnSt_bt = RecButton(
        { 360, 400, 240, 72 },
        data->rsc.start_img[0],
        data->rsc.start_img[1]
    );
    data->menu.apple_bt = CirButton(
        {480, 270},
        50,
        data->rsc.apple_big_img,
        data->rsc.apple_big_img
    );
}


int GetArenaWidth(MenuData* menu)
{
    return menu->arenaWidth;
}
int GetArenaHeight(MenuData* menu)
{
    return menu->arenaHeight;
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

bool ArenaSetupUpdate(MenuData* menu)
{
    UpdateSlider({ 350, 260, 260, 12 }, menu->arenaWidth, menu->draggingWidth); //width slider
    UpdateSlider({ 350, 340, 260, 12 }, menu->arenaHeight, menu->draggingHeight); //height slider

    return menu->ArnSt_bt.IsClicked();
}

static void DrawSlider
(
    Rectangle bounds,
    int value,
    const char* label,
    RscData* rsc
)
{
    float ratio = (value - 5) / 15.0f;
    float knobX = bounds.x + ratio * bounds.width;

    DrawTextEx( // option title
        rsc->pixeloid,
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
        rsc->pixeloid,
        TextFormat("%d", value),
        {bounds.x + bounds.width-20,
        bounds.y - 35},
        20,
        0.5,
        Grey[5]
    );
}

void ArenaSetupDraw(Data* data)
{
    // Interface background
    DrawRectangle(250, 120, 460, 400, Grey[1]); //background
    DrawRectangleLinesEx({250, 120, 460, 400}, 2, Grey[3]); // outline
    DrawTextEx( //title
        data->rsc.pixeloid,
        "ARENA CONFIGURATION",
        { 340, 155 },
        28,
        1,
        Grey[5]
    );

    DrawSlider({ 350, 260, 260, 12 }, data->menu.arenaWidth, "Width", &data->rsc); // width slider
    DrawSlider({ 350, 340, 260, 12 }, data->menu.arenaHeight, "Height", &data->rsc); //height slider
    data->menu.ArnSt_bt.Draw();
}

//in game overlaty
void OverlayDraw()
{
    DrawRectangle(16, 16, 4, 508, Grey[1]);
    DrawRectangle(212, 16, 4, 508, Grey[1]);
    DrawRectangle(16, 16, 200, 4, Grey[1]);
    DrawRectangle(16, 520, 200, 4, Grey[1]);

    DrawRectangle(744, 16, 4, 508, Grey[1]);
    DrawRectangle(940, 16, 4, 508, Grey[1]);
    DrawRectangle(744, 16, 200, 4, Grey[1]);
    DrawRectangle(744, 520, 200, 4, Grey[1]);
}


