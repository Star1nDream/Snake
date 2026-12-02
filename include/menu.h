#pragma once
#include "button.h"
#define GRID 24

extern RecButton start_bt, ArnSt_bt;
extern CirButton apple_bt;

void UIInnit();

int GetArenaWidth();
int GetArenaHeight();

bool ArenaSetupUpdate();
void ArenaSetupDraw();

void OverlayDraw();
