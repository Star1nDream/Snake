#pragma once

struct Data;

struct MapData
{
    int w=20;
    int h=20;
    int map_x;
    int map_y;
};


void MapInnit(Data* data);
void MapDraw(MapData* map);