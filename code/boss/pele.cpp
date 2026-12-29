#include "pele.h"
#include "data.h"
#include "snake.h"

Pele::Pele(Data* data)
{
    this->data= data;
}

void Pele::Innit()
{
    TraceLog(LOG_INFO, "Pele innit");
    
    pass_count = 0;
    lava_cd = 10;  
    fail=false;
    for(int i=0; i<20; i++)
    {
        lava_row[0][i]= false;
        lava_row[1][i]= false;
    }
    preTimer = 1;
    warning = false;
    //DialogueShow(data, lines[GetRandomValue(0, 1)], 3);
}
void Pele::SkillInnit(Data* data)
{

    //DialogueShow(data, lines[GetRandomValue(2, 4)], 3);
}

void Pele::LavaGen(Data* data)
{
    gen_row = -1;
    while(gen_row == -1 || lava_row[on_y][gen_row])
    {
        gen_row = GetRandomValue(0, 19);
        on_y = GetRandomValue(0, 1);
    }
    dir = GetRandomValue(0, 1);
    if(dir == 0)
    {
        dir--;
    }
    on_x = (on_y+1)%2;
    warning = true;
}


void Pele::LavaUpdate()
{
    if(warning)
    {
        preTimer -=GetFrameTime();
        if(preTimer <= 0)
        {
            lava_gen = true;
            warning = false;

            
        }
    }

}

int Lachesis::Update()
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

void Lachesis::Draw(Data* data)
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

void Pele::PreDraw(Data* data)
{
    return;
}
