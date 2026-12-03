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

};

void UIInnit(Data* data);

bool ArenaSetupUpdate(MenuData* menu);
void ArenaSetupDraw(Data* data);

void OverlayDraw();
