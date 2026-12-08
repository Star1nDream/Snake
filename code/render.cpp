#include "menu.h"
#include "flow.h"
#include "map.h"
#include "raylib.h"
#include "snake.h"
#include "data.h"
#include "color.h"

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
            data->menu.set_bt.Draw();
            MapDraw(&data->map);
            DrawTexture(data->rsc.lachesis, 748, 20, WHITE);////////temp//////move/this/later/////////
            DrawTexture(data->rsc.lachesis_select, data->map.map_x+5*GRID, data->map.map_y+5*GRID, WHITE);
            OverlayDraw();
            SnakeDraw(data);
            break;
        }
        case PAUSED:
        {
            SetDraw(data);
            break;
        }
        case DEATH_ANIM:
        {
            MapDraw(&data->map);
            OverlayDraw();
            SnakeDraw(data);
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

