#include "lachesis.h"
#include "data.h"

Lachesis::Lachesis(Data* data)

{
    this->data= data;
}
void Lachesis::Innit()
{
    pass_count = 0;
    skillCD = 0;
    routeTimer = 0;
    fail=false;
    active=false;
    gen=false;
}
void Lachesis::SkillInnit()
{
    skillCD=0;
    routeTimer=0;
    tile_count=0;
    aniTimer=0;
    active=true;
    gen=true;
}

bool Lachesis::DeployTile(cord target, int n)
{
    int x=target.x + mhtMap[n].x;
    int y=target.y + mhtMap[n].y;
    if(x<0 || x>19 || y<0 || y>19 || data->map.ocupy[x][y]==1) //check if current choice is valid
    {
        return 0;
    } 
    data->map.ocupy[x][y]=1;
    tile_map[x][y]=1;
    tile_count++;
    return 1;
}

void Lachesis::SkillGen()
{
    
    aniTimer+= GetFrameTime();
    if(aniTimer >= anigap)
    {
        int n = GetRandomValue(0, 19);
        if(tile_count==0)
        {
            target={GetRandomValue(0,19), GetRandomValue(0, 19)};
        }
        int try_count = 0;
        while(!DeployTile(target, n) && try_count<20)//try to deploy until success
        {
            n++;
            if(n>19)
            {
                n=0;
            }
            try_count++;
        }///////add fail-to-gen prot
        aniTimer=0;
    }
}

void Lachesis::SkillUpdate()
{
    

}

void Lachesis::Update()
{
    skillCD += GetFrameTime();
    routeTimer += GetFrameTime();
    if(routeTimer >= timer)
    {
        fail = true;
        return;
    }
    if(pass_count== pass)
    {
        return;
    }

    if(skillCD >= cd)
    {
        SkillInnit();
    }
    if(active)
    {
        SkillUpdate();
    }
}