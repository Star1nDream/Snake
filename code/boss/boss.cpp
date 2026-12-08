#include "boss.h"
#include "lachesis.h"
#include "data.h"


static std::unique_ptr<Boss> currentBoss;

void BossInnit(BossData* boss)
{
    boss->bossTimer=0;
    boss->fighting=0;
}

void BossManager(BossData* boss)//rework later
{
    boss->bossTimer += GetFrameTime();
    if(boss->bossTimer >= bossgap)
    {
        BossID id;
        id = LACHESIS ; 
        BossPoint(id);
    }
    
}

void BossPoint(BossID id)
{
    switch (id)
    {
        case LACHESIS:
            currentBoss = std::make_unique<Lachesis>();
            break;

    }

    currentBoss->Innit();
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