#include "menu.h"
#include "flow.h"
#include "map.h"

void Render()
{
    switch (GetGameState())
    {
        case MAIN_MENU:
        {
            MenuDraw();
            break;
        }
        case ARENA_SETTING:
        {
            ArenaSetupDraw();
            break;
        }
        case PLAYING:
        {
            MapDraw();
            OverlayDraw();
            break;
        }

    }
}