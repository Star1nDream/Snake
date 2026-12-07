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

    data->menu.set_bt = CirButton(
        {35, 35},
        15,
        data->rsc.set,
        data->rsc.set
    );
    data->menu.quit_bt = RecButton(
        { 220, 400, 240, 72 },
        data->rsc.quit_img[0],
        data->rsc.quit_img[1]
    );
    data->menu.resume_bt = RecButton(
        { 490, 400, 240, 72 },
        data->rsc.resume_img[0],
        data->rsc.resume_img[1]
    );
    data->menu.bgm_sl = Slider(
        { 350, 260, 260, 12 },
        "Music",
        data->rsc.pixeloid,
        0,
        100,
        100
    );
    data->menu.sfx_sl = Slider(
        { 350, 340, 260, 12 },
        "Effect",
        data->rsc.pixeloid,
        0,
        100,
        100
    );

    data->menu.retry_bt = RecButton(
        { 490, 400, 240, 72 },
        data->rsc.retry_img[0],
        data->rsc.retry_img[1]
    );
}
/////////////////////PAUSE MENU/////////////////////////////////
void VolumeInput(Data* data)
{
    data->menu.bgm_sl.Update();
    data->menu.sfx_sl.Update();

    SetMusicVolume(data->rsc.bgm_1, data->menu.bgm_sl.GetValue()*0.01);//mod into playlist type when I import more files
    //SetSoundVolume(, data->menu.sfx_sl.GetValue()*0.01);
}
bool Quit(MenuData* menu)
{
    return menu->quit_bt.IsClicked();
}
bool Resume(MenuData* menu)
{
    return menu->resume_bt.IsClicked();
}

void SetDraw(Data* data)
{
    DrawRectangle(190, 120, 575, 400, Grey[1]); //background
    DrawRectangleLinesEx({190, 120, 575, 400}, 2, Grey[3]); // outline
    DrawTextEx( //title
        data->rsc.pixeloid,
        "SETTING",
        { 425, 155 },
        28,
        1,
        Grey[5]
    );

    data->menu.bgm_sl.Draw();
    data->menu.sfx_sl.Draw();
    data->menu.quit_bt.Draw();
    data->menu.resume_bt.Draw();
}

/////////////////////arena setting panel///////////////////////////////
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

//////////////////////////in game overlay/////////////////////////////
void OverlayDraw()
{
    DrawRectangle(16, 16, 4, 508, Grey[1]);
    DrawRectangle(212, 16, 4, 508, Grey[1]);
    DrawRectangle(16, 16, 200, 4, Grey[1]);
    DrawRectangle(16, 520, 200, 4, Grey[1]);

    DrawRectangle(748, 213, 192, 2, Grey[1]); // line between boss protrait and dialog box
    DrawRectangle(744, 16, 4, 508, Grey[1]);
    DrawRectangle(940, 16, 4, 508, Grey[1]);
    DrawRectangle(744, 16, 200, 4, Grey[1]);
    DrawRectangle(744, 520, 200, 4, Grey[1]);
}

//////////////////////////GameOver////////////////////
bool RetryUpdate(MenuData* menu)
{
    return menu->retry_bt.IsClicked();
}
