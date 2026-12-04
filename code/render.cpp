#include "menu.h"
#include "flow.h"
#include "map.h"
#include "raylib.h"
#include "snake.h"
#include "data.h"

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
            OverlayDraw();
            SnakeDraw(data);
            break;
        }
        case PAUSED:
        {
            SetDraw(data);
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