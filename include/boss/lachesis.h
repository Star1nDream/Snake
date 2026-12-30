#pragma once

#include "boss.h"
#include "dialog.h"

#define cd 11.5
#define RouteTimeLimit 10.5
#define anigap 0.135
#define tilecap 5


 


class Lachesis : public Boss
{
public:
    Lachesis(Data* data);

    void Innit() override;
    int Update() override;
    void Draw(Data* data) override;
    void PreDraw(Data* data) override;
    //bool Finished() override;
    //bool Failed() override;

    void SkillInnit(Data* data);
    void SkillGen();
    void SkillUpdate();
    bool DeployTile(cord target, int tc);



private:
    Data* data;
    int pass_count;
    int pass = 3;
    bool fail;
    float skillCD;
    float routeTimer;
    float aniTimer;
    bool active, gen;
    int dir;
    int tile_count, gen_count;
    cord target;
    bool tile_map[20][20]={0};

    /*cord mhtMap[12] = {{0, 3}, {-1, 2}, {-2, 1},
                        {-3, 0}, {-2, -1}, {-1, -2},
                        {0, -3}, {1, -2}, {2, -1},
                        {3, 0}, {2, 1}, {1, 2}};*/
    cord mhtMap[16] = {{0, 4}, {-1, 3}, {-2, 2}, {-3, 1},
                        {-4, 0}, {-3, -1}, {-2, -2}, {-1, -3},
                        {0, -4}, {1, -3}, {2, -2}, {3, -1},
                        {4, 0}, {3, 1}, {2, 2}, {1, 3}};
    /*cord mhtMap[20]={{0, 5}, {-1, 4}, {-2, 3}, {-3, 2},{-4, 1},
                {-5, 0}, {-4, -1}, {-3, -2}, {-2, -3}, {-1, -4},
                {0, -5}, {1, -4}, {2, -3}, {3, -2}, {4, -1},
                {5, 0}, {4, 1}, {3, 2}, {2, 3}, {1, 4}};*/

    std::string lines[14]= {
        "Let us see how far yours shall reach.",
        "I found you.\n Soon, fate will, too",
        "A path has been assigned.\n Follow where fate has placed you",
        "Your next steps have been measureed.\n Do not deviate.\n Do not stray.",
        "Let your future be shown.\n One point... and another.",
        "Very well.\n May your thread carry you far.",
        "Go on.\n Your thread does not end here.",
        "Measurements have been completed.\n Carry on, if you may.",
        "Your thread has been measured.\n There is no further to go.",
        "You failed to follow your path.\n And there is none for you in front.",
        "Those who defy fate destroy their own future.",
        "Interesting.",
        "Fabulous.",
        "Well measured."
    };
};