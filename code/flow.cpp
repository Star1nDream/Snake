#include "flow.h"
#include "menu.h"
#include "map.h"
#include "snake.h"
#include "data.h"
#include "apple.h"
#include "booster.h"
#include "boss.h"
#include "shield.h"
#include "sub.h"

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
                data->flow.state= GAME_SETUP;
            }
            if (data->menu.set_bt.IsClicked())
            {
                data->flow.past_state= data->flow.state;
                data->flow.state = PAUSED ;
            }
            break;
        case GAME_SETUP:
        {
            SnakeSetup(data);
            if(data->flow.mode == NORMAL)
            {
                data->flow.state = ARENA_SETTING;
            }
            else
            {
                
                data->map.w = 20;
                data->map.h = 20;
                SnakeSetup(data);
                AppleSpawn(data);
                BoosterReset(data);
                BossInnit(data);
                ShieldReset(data);
                SubReset(data);
                MapInnit(data);
                data->flow.state = PLAYING;
            }
            break;
        }
        case ARENA_SETTING:
        {
            if (ArenaSetupUpdate(&data->menu))
            {
                MapInnit(data);
                SnakeSetup(data);
                AppleSpawn(data);
                BoosterReset(data);
                ShieldReset(data);
                SubReset(data);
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
            BoosterUpdate(data);
            ShieldUpdate(data);
            SubUpdate(data);
            SnakeLogic(data);
            if(GetGameOver(&data->snake)==true)
            {
                TraceLog(LOG_INFO, "DEAD");
                data->flow.state = DEATH_ANIM;
            }
            if (data->menu.set_bt.IsClicked())
            {
                data->flow.past_state= data->flow.state;
                data->flow.state = PAUSED ;
            }
            if(data->flow.mode == HARD)
            {
                BossManager(data);
                BossUpdate(data);
                DialogueUpdate(data);
            }
            break;
        case PAUSED:
            VolumeInput(data);
            if(Quit(&data->menu))
            {
                if(data->flow.past_state == MAIN_MENU)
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
        case DEATH_ANIM:
        {
            DialogueUpdate(data);
            if(SnakeDTimeUpdate(&data->snake) && !data->dialog.active)
            {
                data->flow.state = GAME_OVER;
            }
            break;
        }
        case GAME_OVER:
            data->boss.nowboss = NONE;
            if(RetryUpdate(&data->menu))
            {
                data->flow.state = GAME_SETUP;
            }
            if(Quit(&data->menu))
            {
                data->flow.state = MAIN_MENU;
            }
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