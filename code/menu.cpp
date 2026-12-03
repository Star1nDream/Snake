#include "raylib.h"
#include "menu.h"
#include "data.h"
#include <math.h>
#include "color.h"
#include "button.h"
#include "slider.h"


void UIInnit(Data* data)
{
    data->menu.start_bt = RecButton(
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

    data->menu.ArnSt_bt = RecButton(
        { 360, 400, 240, 72 },
        data->rsc.start_img[0],
        data->rsc.start_img[1]
    );
    data->menu.W_sl = Slider(
        { 350, 260, 260, 12 },
        "Width",
        data->rsc.pixeloid,
        5,
        20,
        10
    );
    data->menu.H_sl = Slider(
        { 350, 340, 260, 12 },
        "Height",
        data->rsc.pixeloid,
        5,
        20,
        10
    );

    data->menu.quit_bt = RecButton(
        { 100, 400, 240, 72 },
        data->rsc.start_img[0],
        data->rsc.start_img[1]
    );
    data->menu.resume_bt = RecButton(
        { 520, 400, 240, 72 },
        data->rsc.start_img[0],
        data->rsc.start_img[1]
    );
}


//arena setting panel
bool ArenaSetupUpdate(MenuData* menu)
{
    menu->W_sl.Update();
    menu->H_sl.Update();
    
    return menu->ArnSt_bt.IsClicked();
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

    data->menu.W_sl.Draw();
    data->menu.H_sl.Draw();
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


