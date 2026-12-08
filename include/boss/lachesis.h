#pragma once

#include "boss.h"
#include <vector>

#define cd 15
#define timer 10
#define pass 3

struct cord
{
    int x;
    int y;
};


class Lachesis : public Boss
{
public:
    Lachesis() = default;

    void Innit(Data* data) override;
    void Update(Data* data) override;
    void Draw(Data* data) override;
    bool Finished() override;
    bool Failed() override;

    void SkillUpdate();

private:
    int pass_count;
    bool fail;
    float skillCD;
    float routeTimer;
    std::vector<cord> deploy;
};