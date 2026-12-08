#include "boss.h"
#include "lachesis.h"
#include "data.h"


static std::unique_ptr<Boss> currentBoss;

void BossPoint(Data* data)
{
    switch (data->boss.nowboss)
    {
        case LACHESIS:
            TraceLog(LOG_INFO, "point");
            currentBoss = std::make_unique<Lachesis>(data);
            break;

    }

    currentBoss->Innit();
}

void BossInnit(Data* data)
{
    data->boss.bossTimer=89;
    data->boss.fighting=0;
    if(currentBoss != NULL)
    {
        currentBoss->Innit();
    }
    
}

void BossManager(Data* data)//rework later
{
    data->boss.bossTimer += GetFrameTime();
    if(data->boss.bossTimer >= bossgap)
    {
        TraceLog(LOG_INFO, "manager");
        BossID id;
        id = LACHESIS ; 
        data->boss.nowboss = id;
        BossPoint(data);
        data->boss.bossTimer=0;
    }
    
}

void BossUpdate()
{
    if (currentBoss)
        currentBoss->Update();
}

void BossDraw(Data* data)
{
    if (currentBoss)
        currentBoss->Draw(data);
}