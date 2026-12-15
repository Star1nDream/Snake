#pragma once

#include "boss.h"
#include "dialog.h"

enum Stage
{
    GEN,
    WINDUP,
    FIND
};

class Cthulhu : public Boss
{
public:
    Cthulhu(Data* data);

    void Innit() override;
    int Update() override;
    void Draw(Data* data) override;

    void gen_innit();
    void offset(int index);
    void altar_gen();
    bool altar_cal();
    void altar_apply();
    void wallfy();
    void altar_detect();
    void eye_gen();
    void eye_update();
    void fogUpdate();
    //void find_Update();
    //void skill();

private:
    int pass = 5;
    int fail = 3;
    float fogtimegap = 1.9;

    Data* data;
    int pass_count;
    int fail_count;
    Stage stage;
    float windupTimer, fogTimer;

    cord altar_cord[4];
    int exit_index;
    int rotate;
    cord eye_pos;
    int fog_rad;
    bool fogMap[20][20];

    cord CrossMap[4]={{11, 9}, {9, 7}, {7, 9}, {9, 11}};
    cord XMap[4]={{11, 11}, {11, 7}, {7, 7}, {7, 11}}; //Merry Xmas lol

    std::string lines[14]= {
        
    };
};