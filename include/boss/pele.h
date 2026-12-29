#pragma once

#include "boss.h"
#include "dialog.h"




class Pele : public Boss
{
public:
    Pele(Data* data);

    void Innit() override;
    int Update() override;
    void Draw(Data* data) override;
    void PreDraw(Data* data) override;

    void SkillInnit(Data* data);
    void LavaGen(Data* data);
    void LavaUpdate();



private:
    Data* data;
    int pass_count, pass;
    float lava_cd;
    bool fail;
    bool lava_row[2][20];
    int gen_row, on_x, on_y, dir;
    bool warning, lava_gen;
    float preTimer;
    cord next_lava;

    std::string lines[14]= {
        
    };
};