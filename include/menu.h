#pragma once
#include "button.h"
#include "slider.h"

struct Data;

struct MenuData
{
    RecButton start_bt, ArnSt_bt;
    CirButton apple_bt;
    Slider W_sl, H_sl;
    RecButton quit_bt, resume_bt;
    Slider bgm_sl, sfx_sl;
    CirButton set_bt;
    RecButton retry_bt;

};

void UIInnit(Data* data);

void VolumeInput(Data* data);
bool Quit(MenuData* menu);
bool Resume(MenuData* menu);
void SetDraw(Data* data);

bool ArenaSetupUpdate(MenuData* menu);
void ArenaSetupDraw(Data* data);

void OverlayDraw();

bool RetryUpdate(MenuData* menu);