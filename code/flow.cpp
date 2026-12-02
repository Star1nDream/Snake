#include "flow.h"
#include "menu.h"
#include "map.h"

static GameState state = MAIN_MENU;

void FlowInit()
{
    state = MAIN_MENU;
}

void FlowUpdate()
{
    switch (state)
    {
        case MAIN_MENU:
            if (MenuUpdate())
            {
                state = ARENA_SETTING;
            }
            break;
        case ARENA_SETTING:
        {
            if (ArenaSetupUpdate())
            {

                MapInnit();
                state = PLAYING;
            }
        }
        case PLAYING:
            // Gameplay update
            break;

        case PAUSED:
            // Pause menu update
            break;

        case GAME_OVER:
            // Game over interaction
            break;
    }
}

GameState GetGameState()
{
    return state;
}