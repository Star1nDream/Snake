#pragma once
#include "raylib.h"
#include "snake.h"
    
struct Data;

struct AppleData
{
    Point pos;
    bool active = false;
};

void AppleSpawn(Data* data);
bool AppleCheckEat(Data* data, Point nextHead);
void AppleDraw(Data* data);