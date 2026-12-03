#pragma once

#include "flow.h"
#include "map.h"
#include "RSCManager.h"
#include "menu.h"
#include "snake.h"

#define GRID 24

struct Data
{
    FlowData flow;
    MapData map;
    RscData rsc;
    MenuData menu;
    SnakeData snake;
};