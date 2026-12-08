#pragma once

#include "boss.h"
#include <vector>

#define cd 15
#define timer 10
#define anigap 0.1
#define pass 3

struct cord
{
    int x;
    int y;
};

cord mhtMap[20]={{0, 5}, {-1, 4}, {-2, 3}, {-3, 2},{-4, 1},
                {-5, 0}, {-4, -1}, {-3, -2}, {-2, -3}, {-1, -4},
                {0, -5}, {1, -4}, {2, -3}, {3, -2}, {4, -1},
                {5, 0}, {4, 1}, {3, 2}, {2, 3}, {1, 4}};

class Lachesis : public Boss
{
public:
    Lachesis(Data* data);

    void Innit() override;
    void Update() override;
    void Draw(Data* data) override;
    bool Finished() override;
    bool Failed() override;

    void SkillGen();
    void SkillUpdate();
    bool DeployTile(cord target, int n);

private:
    Data* data;
    int pass_count;
    bool fail;
    float skillCD;
    float routeTimer;
    float aniTimer;
    int tile_count;
    cord target;    
    std::vector<cord> deploy;
};