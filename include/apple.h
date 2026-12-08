#pragma once
#include "raylib.h"

struct Data;
struct Point; // 若 Point 定義在 data.h 或 map.h，請直接 #include 該標頭檔

struct AppleData
{
    Point pos;
    bool active = false; // 標記場上目前有沒有蘋果（若全地圖滿格則為 false）
};

void AppleSpawn(Data* data);
bool AppleCheckEat(Data* data, Point nextHead);
void AppleDraw(Data* data);