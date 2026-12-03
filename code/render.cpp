#include "menu.h"
#include "flow.h"
#include "map.h"
#include "raylib.h"
#include "snake.h"

void Render(FlowData* flow, MapData* map)
{
    switch (GetGameState(flow))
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
            MapDraw(map);
            OverlayDraw();
            SnakeDraw();
            break;
        }

    }
}