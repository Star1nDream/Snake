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
        altar_cord[i]={-1, -1};
    }
    exit_index = -1;
    rotate = 0;
    pass_count = 0;
    fail_count = 0;
    gen = true;
    windup = false;
    windupTimer = 1.5;
    find = false;
   
    //DialogueShow(data, lines[GetRandomValue(0, 1)], 3);
}

void Cthulhu::wallfy()
{
    for(int i=0;i<4;i++)
    {
        if(i != exit_index)
        {
            for(int j=0;j<2;j++)
            {
                for(int k=0;k<2;k++)
                {
                    data->map.wall[altar_cord[i].x + j][altar_cord[i].y + k] = true;
                }
            }
        }
    }
}

void Cthulhu::altar_apply()
{
    for(int i=0;i<4;i++)
    {
        for(int j=0;j<2;j++)
        {
            for(int k=0;k<2;k++)
            {
                data->map.ocupy[altar_cord[i].x + j][altar_cord[i].y + k] = true;
                /*if(i != exit_index)
                {
                    data->map.wall[altar_cord[i].x + j][altar_cord[i].y + k] = true;    
                }*/
            }
        }
    }
}

void Cthulhu::offset(int index)
{
    rotate = 0;
    int t = GetRandomValue(1,3);
    int ox = GetRandomValue(-2,2);
    int oy = GetRandomValue(-2,2);
    switch (t)
    {
        case 1:
        {
            altar_cord[index].x += ox;
            if(ox == 0)
            {
                rotate = 1;
            }
            break;
        }
        case 2:
        {
            altar_cord[index].y += oy;
            if(oy == 0)
            {
                rotate = 1;
            }
            break;
        }
        case 3:
        {
            altar_cord[index].x += ox;
            altar_cord[index].y += oy;
            if(ox == 0 || oy == 0)
            {
                rotate = 1;
            }
            break;
        }
    }
    return;
}

bool Cthulhu::altar_cal()
{
    for(int i=0;i<4;i++)
    {
        for(int j=0;j<2;j++)
        {
            for(int k=0;k<2;k++)
            {
                if(altar_cord[i].x+j < 0 || altar_cord[i].x+j > 19 || altar_cord[i].y+k < 0 || altar_cord[i].y+k > 19)
                {
                    return 0;
                }
                else if(data->map.ocupy[altar_cord[i].x+j][altar_cord[i].y+k])
                {
                    return 0;
                }
            }
        }
    }
    return 1;
}

void Cthulhu::altar_gen()
{
    exit_index = GetRandomValue(0,3);
    int r = GetRandomValue(2,6);
    int t = GetRandomValue(1,2);
    switch (t)
    {
        case 1:
        {
            for(int i=0;i<4;i++)
            {
                altar_cord[i]={(CrossMap[i].x + (int)roundf(cos(i*PI/2)*r)), (CrossMap[i].y - (int)roundf(sin(i*PI/2)*r))};
                if(i == exit_index)
                {
                    offset(i);
                }
            }
            break;
        }
        case 2:
        {
            for(int i=0;i<4;i++)
            {
                altar_cord[i]={(XMap[i].x + (int)roundf(sqrt(2)*sin((2*i+1)*PI/4)*r)), (XMap[i].y + (int)roundf(sqrt(2)*cos((2*i+1)*PI/4)*r))};
                if(i == exit_index)
                {
                    offset(i);
                }
            }
            break;
        }
    }

}

int Cthulhu::Update()
{
    if(pass_count == pass)
    {
        //win=true;
        DialogueShow(data, lines[GetRandomValue(5, 7)], 3);
        return 1;
    }
    if(fail_count == fail)
    {
        TraceLog(LOG_INFO, "failed");
        DialogueShow(data, lines[GetRandomValue(8, 10)], 2);
        return -1;
    }
    while(gen)
    {
        altar_gen();
        if(altar_cal())
        {
            altar_apply();
            gen = false;
            windup = true;
            break;
        }
    }
    if(windup)
    {
        windupTimer -= GetFrameTime();
        if(windupTimer <= 0)
        {
            wallfy();
            windup = false;
            find = true;
        }
    }
    return 0;
}

void Cthulhu::Draw(Data* data)
{
    Texture2D sprite;
    sprite = (skillCD >= cd-0.75 || skillCD <= 1.5 || fail) ? data->rsc.lachesis_skill : data->rsc.lachesis;
    DrawTexture(sprite, 748, 20, WHITE);
    
}