#include "boss.h"
#include "lachesis.h"
#include "cthulhu.h"
#include "data.h"


static std::unique_ptr<Boss> currentBoss;

void BossPoint(Data* data)
{
    switch (data->boss.nowboss)
    {
        case LACHESIS:
            TraceLog(LOG_INFO, "boss: Lachesis");
            currentBoss = std::make_unique<Lachesis>(data);
            break;
        case CTHULHU:
            TraceLog(LOG_INFO, "boss: Cthulhu");
            currentBoss = std::make_unique<Cthulhu>(data);
            break;

    }

    currentBoss->Innit();
}

void BossInnit(Data* data)
{
    data->boss.bossTimer= 29;
    data->boss.fighting= false;
    if(currentBoss != NULL)
    {
        currentBoss->Innit();
    }
    
}

void BossManager(Data* data)//rework later
{
    if(data->boss.fighting == false)
    {
        data->boss.bossTimer += GetFrameTime();
        if(data->boss.bossTimer >= bossgap)
        {
            TraceLog(LOG_INFO, "manager");
            BossID id;
            id = CTHULHU; 
            data->boss.nowboss = id;
            BossPoint(data);
            data->boss.fighting = true;
            data->boss.bossTimer=0;
        }
    }
    
}

void BossUpdate(Data* data)
{
    if (currentBoss && data->boss.fighting)
    {   
        int t = currentBoss->Update();
        if (t == 1)
        {
            data->boss.fighting = false;
        }
        else if(t == -1)
        {
            data->boss.fighting = false;
            data->snake.gameOver = true;
        }
        
    }
}

void BossDraw(Data* data)
{
    if (currentBoss && (data->boss.fighting || data->dialog.active))
        currentBoss->Draw(data);
}