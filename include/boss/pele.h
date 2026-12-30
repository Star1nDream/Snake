#pragma once

#include "boss.h"
#include "dialog.h"
#include <vector>

struct crack_data
{
    cord pos;
    float timer;
};


class Pele : public Boss
{
public:
    Pele(Data* data);

    void Innit() override;
    int Update() override;
    void Draw(Data* data) override;
    void PreDraw(Data* data) override;

    void LavaGen();
    void LavaUpdate();


private:
    Data* data;
    int pass_count, pass;
    float lava_cd, lava_ani_cd;
    bool fail;
    bool lava_row[2][20];
    int gen_row, on_x, on_y, dir; // which row, on x or y axis, twd positive or negative
    bool warning, lava_gen; // status but too lazy to write enum
    float preTimer; // timer for crack pre gen warning
    cord next_lava;
    std::vector<crack_data> crack;

    std::string lines[14]= {
        
    };
};