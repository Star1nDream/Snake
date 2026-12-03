#pragma once

#include "map.h"

enum GameState
{
    MAIN_MENU,
    ARENA_SETTING,
    PLAYING,
    PAUSED,
    GAME_OVER
};

enum GameMode
{
    NORMAL,
    HARD
};

struct FlowData
{
    GameState state;
    GameMode mode;
};


void FlowInit(FlowData* flow);
void FlowUpdate(FlowData* flow, MapData* map);
GameState GetGameState(FlowData* flow);
GameMode GetGamemode(FlowData* flow);