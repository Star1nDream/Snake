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
                    SnakeSetup(data);
                    data->flow.state = PLAYING;
                }
            }
            if (data->menu.set_bt.IsClicked())
            {
                data->flow.past_state= data->flow.state;
                data->flow.state = PAUSED ;
            }
            break;
        case ARENA_SETTING:
        {
            if (ArenaSetupUpdate(&data->menu))
            {
                MapInnit(data);
                SnakeSetup(data);
                data->flow.state = PLAYING;
            }
            if (data->menu.set_bt.IsClicked())
            {
                data->flow.past_state= data->flow.state;
                data->flow.state = PAUSED ;
            }
            break;
        }
        case PLAYING:
            SnakeInput(&data->snake);
            SnakeLogic(data);
            if(GetGameOver(&data->snake)==true)
            {
                TraceLog(LOG_INFO, "DEAD");
                data->flow.state = GAME_OVER;
            }
            if (data->menu.set_bt.IsClicked())
            {
                data->flow.past_state= data->flow.state;
                data->flow.state = PAUSED ;
            }
            break;

        case PAUSED:
            VolumeInput(data);
            if(Quit(&data->menu))
            {
                if(data->flow.past_state == MAIN_MENU || data->flow.past_state == GAME_OVER)
                {
                    CloseWindow();
                }
                else
                {
                    data->flow.state = MAIN_MENU;
                }
            }
            if(Resume(&data->menu))
            {
                data->flow.state = data->flow.past_state;
            }
            break;

        case GAME_OVER:
            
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