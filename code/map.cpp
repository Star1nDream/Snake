#include "menu.h"
#include "map.h"
#include "data.h"
#include "color.h"

int GridToPix(Data* data, int pos, char axis)
{
    switch (axis)
    {
    case 'x':
        return data->map.map_x + GRID*pos;
        break;
    case 'y':
        return data->map.map_y + GRID*pos;
        break;
    }
}

void MapInnit(Data* data)
{
    data->map.w = (data->flow.mode==HARD) ? 20 : data->menu.W_sl.GetValue();
    data->map.h = (data->flow.mode==HARD) ? 20 : data->menu.H_sl.GetValue();
    for(int i=0;i<20;i++)
    {
        for(int j=0;j<20;j++)
        {
            data->map.ocupy[i][j]=0;
            data->map.wall[i][j]=0;
        }
    }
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
    DrawRectangle(map->map_x-2, map->map_y+GRID*map->h-2, GRID*map->w+4, 4, Grey[2]);
}
