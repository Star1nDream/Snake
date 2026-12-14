#include "cthulhu.h"
#include "data.h"
#include <math.h>

Cthulhu::Cthulhu(Data* data)

{
    this->data= data;
}

void Cthulhu::Innit()
{
    TraceLog(LOG_INFO, "Cthulhu innit");
    
    for(int i=0;i<4;i++)
    {
        altar_cord[i]={0, 0};
    }
    exit = {0,0};
   
    //DialogueShow(data, lines[GetRandomValue(0, 1)], 3);
}

void Cthulhu::wallfy(int index)
{
    data->map.wall[altar_cord[index].x][altar_cord[index].y] = true;
    data->map.wall[altar_cord[index].x+1][altar_cord[index].y] = true;
    data->map.wall[altar_cord[index].x][altar_cord[index].y+1] = true;
    data->map.wall[altar_cord[index].x+1][altar_cord[index].y+1] = true;

    data->map.ocupy[altar_cord[index].x][altar_cord[index].y] = true;
    data->map.ocupy[altar_cord[index].x+1][altar_cord[index].y] = true;
    data->map.ocupy[altar_cord[index].x][altar_cord[index].y+1] = true;
    data->map.ocupy[altar_cord[index].x+1][altar_cord[index].y+1] = true;
}

void Cthulhu::dewallfy(int index)
{
    data->map.wall[altar_cord[index].x][altar_cord[index].y] = false;
    data->map.wall[altar_cord[index].x+1][altar_cord[index].y] = false;
    data->map.wall[altar_cord[index].x][altar_cord[index].y+1] = false;
    data->map.wall[altar_cord[index].x+1][altar_cord[index].y+1] = false;

    data->map.ocupy[altar_cord[index].x][altar_cord[index].y] = false;
    data->map.ocupy[altar_cord[index].x+1][altar_cord[index].y] = false;
    data->map.ocupy[altar_cord[index].x][altar_cord[index].y+1] = false;
    data->map.ocupy[altar_cord[index].x+1][altar_cord[index].y+1] = false;
}

void Cthulhu::offset(int index)
{
    int t = GetRandomValue(1,3);
    int o = GetRandomValue(-2,2);
    switch (t)
    {
        case 1:
        {
            altar_cord[index].x += o;
            break;
        }
        case 2:
        {
            altar_cord[index].y += o;
            break;
        }
        case 3:
        {
            altar_cord[index].x += o;
            altar_cord[index].y += o;
            break;
        }
    }
    data->map.ocupy[altar_cord[index].x][altar_cord[index].y] = true;
    data->map.ocupy[altar_cord[index].x+1][altar_cord[index].y] = true;
    data->map.ocupy[altar_cord[index].x][altar_cord[index].y+1] = true;
    data->map.ocupy[altar_cord[index].x+1][altar_cord[index].y+1] = true;
    exit = altar_cord[index];
    return;
}

void Cthulhu::altar_gen()
{
    int ans = GetRandomValue(0,3);
    int r = GetRandomValue(0,6);
    int t = GetRandomValue(1,2);
    switch (t)
    {
        case 1:
        {
            for(int i=0;i<4;i++)
            {
                altar_cord[i]={(CrossMap[i].x + cos(i*PI/2)*r), (CrossMap[i].y + sin(i*PI/2)*r)};
                if(i == ans)
                {
                    offset(i);
                }
                else
                {
                    wallfy(i);
                }
            }
            break;
        }
        case 2:
        {
            for(int i=0;i<4;i++)
            {
                altar_cord[i]={(XMap[i].x + sqrt(2)*sin((2*i+1)*PI/4)*r), (XMap[i].y + sqrt(2)*cos((2*i+1)*PI/4)*r)};
                if(i == ans)
                {
                    offset(i);
                }
                else
                {
                    wallfy(i);
                }
            }
            break;
        }
    }

}

int Cthulhu::Update()
{
    skillCD += GetFrameTime();
    routeTimer += GetFrameTime();
    if(pass_count== pass)
    {
        //win=true;
        DialogueShow(data, lines[GetRandomValue(5, 7)], 3);
        return 1;
    }
    if(fail)
    {
        TraceLog(LOG_INFO, "failed");
        DialogueShow(data, lines[GetRandomValue(8, 10)], 2);
        return -1;
    }
    if(skillCD >= cd)
    {
        SkillInnit(data);
        TraceLog(LOG_INFO, "skill");
    }
    if(gen)
    {
        SkillGen();
    }
    if(active)
    {
        SkillUpdate();
    }
    return 0;
}

void Cthulhu::Draw(Data* data)
{
    Texture2D sprite;
    sprite = (skillCD >= cd-0.75 || skillCD <= 1.5 || fail) ? data->rsc.lachesis_skill : data->rsc.lachesis;
    DrawTexture(sprite, 748, 20, WHITE);
    for(int i=0; i<20 ; i++)
    {
        for(int j=0; j<20 ; j++)
        {
            if(tile_map[i][j])
            {
                DrawTexture(data->rsc.lachesis_select, 
                            data->map.map_x + GRID*i,
                            data->map.map_y + GRID*j,
                            WHITE);
            }
        }
    }
}