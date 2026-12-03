#include "flow.h"
#include "menu.h"
#include "map.h"
#include "snake.h"


void FlowInit(FlowData* flow)
{
    flow ->mode = NORMAL;
    flow ->state = MAIN_MENU;
}

void FlowUpdate(FlowData* flow, MapData* map)
{
    switch (flow -> state)
    {
        case MAIN_MENU:
            if (apple_bt.IsClicked())
            {
                if(flow->mode == NORMAL)
                {
                    flow->mode = HARD;
                    TraceLog(LOG_INFO, "GameMode: Hard");
                }
                else
                {
                    flow->mode = NORMAL;
                    TraceLog(LOG_INFO, "GameMode: Normal");
                }
            }
            if (start_bt.IsClicked())
            {
                if(flow->mode == NORMAL)
                {
                    flow->state = ARENA_SETTING;
                }
                else
                {
                    flow->state = PLAYING;
                }
            }
            break;
        case ARENA_SETTING:
        {
            if (ArenaSetupUpdate())
            {
                MapInnit(map);
                flow->state = PLAYING;
            }
            break;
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

GameState GetGameState(FlowData* flow)
{
    return flow->state;
}
GameMode GetGamemode(FlowData* flow)
{
    return flow->mode;
}