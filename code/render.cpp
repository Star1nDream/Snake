#include "menu.h"
#include "flow.h"
#include "map.h"
#include "raylib.h"
#include "snake.h"
#include "data.h"
#include "color.h"
#include "apple.h"
#include "booster.h"
#include "boss.h"
#include "shield.h"
#include "sub.h"

void GameOverDraw(Data* data)
{
    data->menu.quit_bt.Draw();
    data->menu.retry_bt.Draw();
    DrawTextEx(
        data->rsc.alagard,
        "Your Journey Ends Here.",
        { 110, 185 },
        61,
        1.5,
        Grey[5]
    );
    DrawTextEx(
        data->rsc.alagard,
        "...or is it?",
        { 420, 265 },
        28,
        1,
        Grey[5]
    );
}

void Render(Data* data)
{
    switch (GetGameState(&data->flow))
    {
        case MAIN_MENU:
        {
            data->menu.start_bt.Draw();
            data->menu.apple_bt.Draw();
            data->menu.set_bt.Draw();
            break;
        }
        case ARENA_SETTING:
        {
            data->menu.set_bt.Draw();
            ArenaSetupDraw(data);
            break;
        }
        case PLAYING:
        {
            if(data->flow.mode == HARD)
            {
                BGPreDraw(data);
            }
            data->menu.set_bt.Draw();
            MapDraw(&data->map);
            AppleDraw(data);
            BoosterDraw(data);
            ShieldDraw(data);
            SubDraw(data);
            OverlayDraw();
            ShieldHUDDraw(data);
            SnakeDraw(data);
            if(data->flow.mode == HARD)
            {
                BossDraw(data);
                DialogueDraw(data);
            }
            break;
        }
        case PAUSED:
        {
            SetDraw(data);
            break;
        }
        case DEATH_ANIM:
        {
            if(data->flow.mode == HARD)
            {
                BGPreDraw(data);
            }
            OverlayDraw();
            //ShieldHUDDraw(data);
            SnakeDraw(data);
            if(data->flow.mode == HARD)
            {
                BossDraw(data);
                DialogueDraw(data);
            }
            break;
        }
        case GAME_OVER:
        {
            GameOverDraw(data);
            break;
        }
    }
}

void MusicInnit(RscData *rsc)
{
    PlayMusicStream(rsc->bgm_1);
}

void MusicUpdate(Data* data)
{
    UpdateMusicStream(data->rsc.bgm_1);
}

