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
    void PreDraw(Data* data) override;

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
    float fogtimegap = 2.15;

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

    std::string lines[9]= {
        "You have come far, little dreamer. Or have you ever left?",
        "So... another visitor from the depths.",
        "How long has it been... since the stars last whispered?",
        "Go, then. The sea shell remember you.",
        "Do not mistake this silence for an ending, little dreamer.",
        "The stars have not yet aligned. We shall meet again.",
        "And so... the dream claims another.",
        "Once you enter the depths, there is no more dawn ahead.",
        "In the silence beneath the waves, your little name shall fade."
    };
};