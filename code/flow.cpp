#include "flow.h"
#include "menu.h"
#include "map.h"
#include "snake.h"

static GameState state = MAIN_MENU;
static GameMode mode = NORMAL;

void FlowInit()
{
    mode = NORMAL;
    state = MAIN_MENU;
}

void FlowUpdate()
{
    switch (state)
    {
        case MAIN_MENU:
            if (apple_bt.IsClicked())
            {
                if(mode == NORMAL)
                {
                    mode = HARD;
                    TraceLog(LOG_INFO, "GameMode: Hard");
                }
                else
                {
                    mode = NORMAL;
                    TraceLog(LOG_INFO, "GameMode: Normal");
                }
            }
            if (start_bt.IsClicked())
            {
                if(mode == NORMAL)
                {
                    state = ARENA_SETTING;
                }
                else
                {
                    state = PLAYING;
                }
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
            SnakeInput();
            SnakeLogic();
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
GameMode GetGamemode()
{
    return mode;
}