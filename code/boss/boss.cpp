#include "boss.h"
#include "lachesis.h"
#include "data.h"


static std::unique_ptr<Boss> currentBoss;

void BossInnit(BossData* boss)
{
    boss->bossTimer=0;
    boss->fighting=0;
}

void BossPoint(Data* data)
{
    switch (data->boss.nowboss)
    {
        case LACHESIS:
            currentBoss = std::make_unique<Lachesis>(data);
            break;

    }

    currentBoss->Innit();
}

void BossManager(Data* data)//rework later
{
    data->boss.bossTimer += GetFrameTime();
    if(data->boss.bossTimer >= bossgap)
    {
        BossID id;
        id = LACHESIS ; 
        BossPoint(data);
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