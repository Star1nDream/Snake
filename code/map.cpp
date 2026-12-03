#include "menu.h"
#include "map.h"
#include "data.h"
#include "color.h"

/*static int w=20;
static int h=20;*/ 

void MapInnit(Data* data)
{
    data->map.w = GetArenaWidth(&data->menu);
    data->map.h = GetArenaHeight(&data->menu);
}

void MapDraw(MapData* map)//if later change reso ->variable-fy 480 and 270 and GRID prob
{
    map->map_x = 480-GRID*map->w/2;
    map->map_y = 270-GRID*map->h/2;
    for(int i=1;i<map->w;i++)
    {
        DrawRectangle(map->map_x+GRID*i-1, map->map_y, 2, GRID*map->h, Grey[1]);
    }
    for(int i=1;i<map->h;i++)
    {
        DrawRectangle(map->map_x, map->map_y+GRID*i-1, GRID*map->w, 2, Grey[1]);
    }
    //outer grid
    DrawRectangle(map->map_x-2, map->map_y, 4, GRID*map->h, Grey[2]);
    DrawRectangle(map->map_x+GRID*map->w-2, map->map_y, 4, GRID*map->h, Grey[2]);
    DrawRectangle(map->map_x-2, map->map_y, GRID*map->w+4, 4, Grey[2]);
    DrawRectangle(map->map_x-2, map->map_y+GRID*map->h/-2, GRID*map->w+4, 4, Grey[2]);
}