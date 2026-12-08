#include "lachesis.h"
#include "data.h"
#include "snake.h"

Lachesis::Lachesis(Data* data)

{
    this->data= data;
}
void Lachesis::Innit()
{
    pass_count = 0;
    skillCD = 13;
    routeTimer = 0;
    fail=false;
    //win = false;
    active=false;
    gen=false;
}
void Lachesis::SkillInnit()
{
    skillCD=0;
    routeTimer=0;
    tile_count=0;
    gen_count=0;;
    aniTimer=0;
    active=true;
    gen=true;
}

bool Lachesis::DeployTile(cord tg, int n)
{
    int x=tg.x + mhtMap[n].x;
    int y=tg.y + mhtMap[n].y;
    if(x<0 || x>19 || y<0 || y>19 || data->map.ocupy[x][y]==1) //check if current choice is valid
    {
        TraceLog(LOG_INFO, TextFormat("fail: [%d][%d] + [%d][%d]", tg.x, tg.y ,mhtMap[n].x , mhtMap[n].y ));
        return 0;
    } 
    data->map.ocupy[x][y]=1;
    tile_map[x][y]=1;
    tile_count++;
    gen_count++;
    target.x += mhtMap[n].x;
    target.y += mhtMap[n].y;
    
    TraceLog(LOG_INFO, TextFormat("gen: [%d][%d] + [%d][%d], %d", tg.x, tg.y ,mhtMap[n].x , mhtMap[n].y , tile_count));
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
        int n = GetRandomValue(0, 11);
        if(gen_count==0)
        {
            target={GetRandomValue(0,19), GetRandomValue(0, 19)};
        }
        int try_count = 0;
        while(!DeployTile(target, n) && try_count <12)//try to deploy until success
        {
            n++;
            if(n>11)
            {
                n=0;
            }
            try_count++;
        }
        if((try_count>11 && gen_count >0) || gen_count >= tilecap )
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
            TraceLog(LOG_INFO, "pass");
            pass_count++;
            active=false;
        }
        return;
    }
    if(routeTimer >= timer)
    {
        fail = true;
    }
}

int Lachesis::Update()
{
    skillCD += GetFrameTime();
    routeTimer += GetFrameTime();
    if(fail)
    {
        return -1;
    }
    if(pass_count== pass)
    {
        //win=true;
        return 1;
    }

    if(skillCD >= cd)
    {
        SkillInnit();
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
    DrawTexture(data->rsc.lachesis, 748, 20, WHITE);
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