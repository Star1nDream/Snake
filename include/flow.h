#pragma once
//#include "data.h"

struct Data;

enum GameState
{
    MAIN_MENU,
    ARENA_SETTING,
    GAME_SETUP,
    PLAYING,
    PAUSED,
    DEATH_ANIM,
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
    GameState past_state;
};


void FlowInit(FlowData* flow);
void FlowUpdate(Data* data);
GameState GetGameState(FlowData* flow);
GameMode GetGamemode(FlowData* flow);