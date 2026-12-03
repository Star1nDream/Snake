#pragma once
#include "button.h"
//#define GRID 24

struct Data;

struct MenuData
{
    RecButton start_bt, ArnSt_bt;
    CirButton apple_bt;
    int arenaWidth = 10;
    int arenaHeight = 10;
    bool draggingWidth = false;
    bool draggingHeight = false;
};

void UIInnit(Data* data);

int GetArenaWidth(MenuData* menu);
int GetArenaHeight(MenuData* menu);

bool ArenaSetupUpdate(MenuData* menu);
void ArenaSetupDraw(Data* data);

void OverlayDraw();
