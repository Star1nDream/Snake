#pragma once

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
void FlowUpdate(FlowData* flow);
GameState GetGameState(FlowData* flow);
GameMode GetGamemode(FlowData* flow);