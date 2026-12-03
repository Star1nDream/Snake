#pragma once

struct Data;

struct MapData
{
    int w;
    int h;
    int map_x;
    int map_y;
};


void MapInnit(Data* data);
void MapDraw(MapData* map);