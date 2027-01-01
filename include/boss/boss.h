#pragma once
#include <memory>

#define bossgap 15
#define bossamount 3

struct cord
{
    int x;
    int y;
};

enum BossID
{
    NONE,
    LACHESIS,
    CTHULHU,
    PELE
};

struct Data;

struct BossData
{
    bool fighting;
    float bossTimer;
    BossID nowboss;
    int boss_index;
};

class Boss
{
public:
    virtual ~Boss() = default;

    virtual void Innit() = 0;
    virtual int Update() = 0;
    //virtual void Collision();
    //virtual bool Finished() =0;
    //virtual bool Failed() = 0;

    virtual void Draw(Data* data) =0; //if need extra animation draw then unify
    virtual void PreDraw(Data* data) =0;
    

protected:
    //virtual void DrawBossSprite(Data* data) = 0;
    //virtual void DrawSpecialEffect(Data* data) {}

    //void DrawHealthBar(Data* data);
    //void DrawDialogue(Data* data);
};


// boss managers
void BossInnit(Data* data);
void BossPoint(Data* data);
void BossManager(Data* data);
void BossUpdate(Data* data);
void BossDraw(Data* data);
void BGPreDraw(Data* data);
//void BossCollision();