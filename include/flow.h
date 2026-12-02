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

void FlowInit();
void FlowUpdate();
GameState GetGameState();