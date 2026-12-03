#include "flow.h"
#include "menu.h"
#include "map.h"
#include "snake.h"
#include "data.h"


void FlowInit(FlowData* flow)
{
    flow ->mode = NORMAL;
    flow ->state = MAIN_MENU;
}

void FlowUpdate(Data* data)
{
    switch (data -> flow.state)
    {
        case MAIN_MENU:
            if (data->menu.apple_bt.IsClicked())
            {
                if(data->flow.mode == NORMAL)
                {
                    data->flow.mode = HARD;
                    TraceLog(LOG_INFO, "GameMode: Hard");
                }
                else
                {
                    data->flow.mode = NORMAL;
                    TraceLog(LOG_INFO, "GameMode: Normal");
                }
            }
            if (data->menu.start_bt.IsClicked())
            {
                if(data->flow.mode == NORMAL)
                {
                    data->flow.state = ARENA_SETTING;
                }
                else
                {
                    data->flow.state = PLAYING;
                }
            }
            break;
        case ARENA_SETTING:
        {
            if (ArenaSetupUpdate())
            {
                MapInnit(&data->map);
                data->flow.state = PLAYING;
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