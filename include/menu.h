#pragma once
#include "button.h"
#define GRID 24


struct MenuData
{
    RecButton start_bt, ArnSt_bt;
    CirButton apple_bt;
    int arenaWidth = 10;
    int arenaHeight = 10;
    bool draggingWidth = false;
    bool draggingHeight = false;
};

void UIInnit();

int GetArenaWidth();
int GetArenaHeight();

bool ArenaSetupUpdate();
void ArenaSetupDraw();

void OverlayDraw();
