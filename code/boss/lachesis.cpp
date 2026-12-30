#include "lachesis.h"
#include "data.h"
#include "snake.h"

Lachesis::Lachesis(Data* data)

{
    this->data= data;
}

void Lachesis::Innit()
{
    TraceLog(LOG_INFO, "Lachesis innit");
    for(int i=0; i<20 ; i++)
    {
        for(int j=0; j<20; j++)
        {
            tile_map[i][j]=0;
        }
    }
    pass_count = 0;
    skillCD = 13;
    routeTimer = 0;
    fail=false;
    //win = false;
    active=false;
    gen=false;
    DialogueShow(data, lines[GetRandomValue(0, 1)], 3);
}
void Lachesis::SkillInnit(Data* data)
{
    skillCD=0;
    routeTimer=0;
    tile_count=0;
    gen_count=0;;
    aniTimer=0;
    active=true;
    gen=true;
    DialogueShow(data, lines[GetRandomValue(2, 4)], 3);
}

bool Lachesis::DeployTile(cord tg, int tc)///////////keep the n and random to turn left and right for a bit
{
    dir += GetRandomValue(-2-tc, 2+tc);
    if(dir<0)
    {
        dir += 32;
        dir %=16;
    }
    else if(dir >15)
    {
        dir %= 16;
    }
    int x=tg.x + mhtMap[dir].x;
    int y=tg.y + mhtMap[dir].y;
    if(x<0 || x>19 || y<0 || y>19 || data->map.ocupy[x][y]==1) //check if current choice is valid
    {
        //TraceLog(LOG_INFO, TextFormat("fail: [%d][%d] + [%d][%d]", tg.x, tg.y ,mhtMap[dir].x , mhtMap[dir].y ));
        return 0;
    } 
    data->map.ocupy[x][y]=1;
    tile_map[x][y]=1;
    tile_count++;
    gen_count++;
    target.x += mhtMap[dir].x;
    target.y += mhtMap[dir].y;
    
    //TraceLog(LOG_INFO, TextFormat("gen: [%d][%d] + [%d][%d], %d", tg.x, tg.y ,mhtMap[dir].x , mhtMap[dir].y , tile_count));
    return 1;
}

void Lachesis::SkillGen()
{
    if(!gen)
    {
        return;
    }
    aniTimer+= GetFrameTime();
    if(aniTimer >= anigap)
    {
        if(gen_count==0)
        {
            target={GetRandomValue(0,19), GetRandomValue(0, 19)};
            dir=GetRandomValue(0, 15);
        }
        int try_count = 0;
        while(!DeployTile(target, try_count) && try_count <20)//try to deploy until success
        {
            dir++;
            try_count++;
        }
        if((try_count>19 && gen_count >0) || gen_count >= tilecap + pass_count )
        {
            gen=false;
        }
        aniTimer=0;
    }
}

void Lachesis::SkillUpdate()
{
    if(tile_map[data->snake.snake[0].x][data->snake.snake[0].y])
    {
        tile_map[data->snake.snake[0].x][data->snake.snake[0].y] = 0;
        tile_count--;
        if(tile_count<=0)
        {
            pass_count++;
            TraceLog(LOG_INFO, TextFormat("pass, %d, %.2f", pass_count, skillCD));
            routeTimer = 0;
            active=false;
            if(pass_count<pass)
            {
                DialogueShow(data, lines[GetRandomValue(11, 13)], 2);
            }
        }
        return;
    }
    if(routeTimer >= RouteTimeLimit-1*pass_count)
    {
        fail = true;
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

void Lachesis::PreDraw(Data* data)
{
    return;
}
