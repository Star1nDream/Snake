#pragma oncew

#include "boss.h"
#include "dialog.h"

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

    void wallfy(int index);
    void dewallfy(int index);
    void offset(int index);
    void altar_gen();




private:
    Data* data;

    cord altar_cord[4];
    cord exit;

    cord CrossMap[4]={{11, 9}, {9, 7}, {7, 9}, {9, 11}};
    cord XMap[4]={{11, 11}, {11, 7}, {7, 7}, {7, 11}};

    std::string lines[14]= {
        
    };
};