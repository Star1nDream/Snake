#pragma once

#include "boss.h"
#include "dialog.h"
#include "map.h"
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
    void ice_gen();
    void ice_update() ;


private:
    Data* data;
    int pass_count, pass;
    bool fail;

    float lava_cd, lava_ani_cd;
    bool lava_row[2][20];
    int gen_row, on_x, on_y, dir; // which row, on x or y axis, twd positive or negative
    bool warning, lava_gen; // status but too lazy to write enum
    float preTimer; // timer for crack pre gen warning
    float decaytime, spawntime;
    cord next_lava;
    std::vector<crack_data> crack;

    cord ice_pos;
    float ice_timer;
    bool icey;

    float core_warning_timer;
    bool core;

    std::string lines[14]= {
        
    };
};