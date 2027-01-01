#include "boss.h"
#include "lachesis.h"
#include "cthulhu.h"
#include "pele.h"
#include "data.h"


static std::unique_ptr<Boss> currentBoss;

void BossPoint(Data* data)
{
    switch (data->boss.nowboss)
    {
        case NONE:
            currentBoss.reset();
            return;
        case LACHESIS:
            TraceLog(LOG_INFO, "boss: Lachesis");
            currentBoss = std::make_unique<Lachesis>(data);
            break;
        case CTHULHU:
            TraceLog(LOG_INFO, "boss: Cthulhu");
            currentBoss = std::make_unique<Cthulhu>(data);
            break;
        case PELE:
            TraceLog(LOG_INFO, "boss: Pele");
            currentBoss = std::make_unique<Pele>(data);
            break;

    }

    currentBoss->Innit(); 
}

void BossInnit(Data* data)
{
    data->boss.bossTimer= 29;
    data->boss.fighting= false;
    data->boss.boss_index = 0;
    data->boss.nowboss = NONE;
    currentBoss.reset();
    /*if(currentBoss != NULL)
    {
        currentBoss->Innit();
    }*/
    
} 

void BossChoose(Data* data)
{
    int c=0;
    while(1)
    {
        c=GetRandomValue(1, bossamount);
        if(c != data->boss.boss_index)
        {
            data->boss.boss_index = c;
            return;
        }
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
            BossChoose(data);
            BossID id = (BossID)data->boss.boss_index;
            //id = LACHESIS; 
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

/*void BossCollision()
{
    if (currentBoss)
    {
        currentBoss->Collision();
    }
}
void Boss::Collision()
{
    return ;
}*/

void BossDraw(Data* data)
{
    if (currentBoss && (data->boss.fighting || data->dialog.active))
        currentBoss->Draw(data);
}

void BGPreDraw(Data* data)
{
    if (currentBoss && (data->boss.fighting || data->dialog.active))
        currentBoss->PreDraw(data);
}
