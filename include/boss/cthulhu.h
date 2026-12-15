#pragma oncew

#include "boss.h"
#include "dialog.h"

#define pass 5
#define fail 3

struct cord
{
    int x;
    int y;
};



class Cthulhu : public Boss
{
public:
    Cthulhu(Data* data);

    void Innit() override;
    int Update() override;
    void Draw(Data* data) override;
    
    void offset(int index);
    void altar_gen();
    bool altar_cal();
    void altar_apply();
    void wallfy();
    //void skill();




private:
    Data* data;
    int pass_count;
    int fail_count;
    bool gen, windup, find;
    float windupTimer;

    cord altar_cord[4];
    int exit_index;
    int rotate;

    cord CrossMap[4]={{11, 9}, {9, 7}, {7, 9}, {9, 11}};
    cord XMap[4]={{11, 11}, {11, 7}, {7, 7}, {7, 11}};

    std::string lines[14]= {
        
    };
};