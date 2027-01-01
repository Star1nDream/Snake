#pragma once

struct Data;

struct MapData
{
    int w=20;
    int h=20;
    int map_x;
    int map_y;
    bool ocupy[20][20]={0};
    bool wall[20][20]={0};
};

int GridToPix(Data* data, int pos, char axis);
void MapInnit(Data* data);
void MapDraw(MapData* map);