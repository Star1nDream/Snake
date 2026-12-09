#pragma once

#include "flow.h"
#include "map.h"
#include "RSCManager.h"
#include "menu.h"
#include "snake.h"
#include "apple.h"
#include "booster.h"
#include "boss.h"
#include "shield.h"
#include "dialog.h"
#include "sub.h"

#define GRID 24

struct Data
{
    FlowData flow;
    MapData map;
    RscData rsc;
    MenuData menu;
    SnakeData snake;
    AppleData apple;
    BoosterData booster;
    BossData boss;
    DialogueData dialog;
    ShieldData shield;
    SubData sub;
};