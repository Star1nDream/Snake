#pragma once

#include "flow.h"
#include "map.h"
#include "RSCManager.h"
#include "menu.h"
#include "snake.h"
#include "apple.h"
<<<<<<< HEAD
#include "booster.h"
=======
#include "boss.h"
>>>>>>> ba3f3afaa3d4bba1eebc284a862a5e269e313b6c

#define GRID 24

struct Data
{
    FlowData flow;
    MapData map;
    RscData rsc;
    MenuData menu;
    SnakeData snake;
    AppleData apple;
<<<<<<< HEAD
    BoosterData booster;
=======
    BossData boss;
>>>>>>> ba3f3afaa3d4bba1eebc284a862a5e269e313b6c
};