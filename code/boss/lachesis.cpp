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
    deploy.clear();
}

bool Lachesis::DeployTile(cord target, int n)
{
    if(data->map.ocupy[target.x][target.y])
    {
        return 0;
    }
    deploy.
}

void Lachesis::SkillGen()
{
    aniTimer+= GetFrameTime();
    if(aniTimer>= anigap)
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

    }
}

void Lachesis::SkillUpdate()
{
    //int tile_count=0;
    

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
        SkillUpdate();
    }
}