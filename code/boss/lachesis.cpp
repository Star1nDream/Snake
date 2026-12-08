#include "lachesis.h"
#include "data.h"

void Lachesis::Innit(Data* data)
{
    pass_count = 0;
    skillCD = 0;
    routeTimer = 0;
    fail=false;
    deploy.clear();
}

void Lachesis::SkillUpdate()
{
    
}

void Lachesis::Update(Data* data)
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