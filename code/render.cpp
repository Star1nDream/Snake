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
            start_bt.Draw();
            apple_bt.Draw();
            break;
        }
        case ARENA_SETTING:
        {
            ArenaSetupDraw();
            break;
        }
        case PLAYING:
        {
            MapDraw(&data->map);
            OverlayDraw();
            SnakeDraw();
            break;
        }

    }
}