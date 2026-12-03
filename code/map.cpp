#include "menu.h"
#include "map.h"
#include "color.h"

/*static int w=20;
static int h=20;*/ 

void MapInnit(MapData* map)
{
    map->w = GetArenaWidth();
    map->h = GetArenaHeight();
}

void MapDraw(MapData* map)
{
    for(int i=1;i<map->w;i++)
    {
        DrawRectangle(480-GRID*(map->w-2*i)/2-1, 270-GRID*map->h/2, 2, GRID*map->h, Grey[1]);
    }
    for(int i=1;i<map->h;i++)
    {
        DrawRectangle(480-GRID*map->w/2, 270-GRID*(map->h-2*i)/2-1, GRID*map->w, 2, Grey[1]);
    }
    //outer grid
    DrawRectangle(480-GRID*map->w/2-2, 270-GRID*map->h/2, 4, GRID*map->h, Grey[2]);
    DrawRectangle(480+GRID*map->w/2-2, 270-GRID*map->h/2, 4, GRID*map->h, Grey[2]);
    DrawRectangle(480-GRID*map->w/2-2, 270-GRID*map->h/2-2, GRID*map->w+4, 4, Grey[2]);
    DrawRectangle(480-GRID*map->w/2-2, 270+GRID*map->h/2-2, GRID*map->w+4, 4, Grey[2]);
}