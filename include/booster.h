#pragma once
#include "raylib.h"
#include "snake.h"

struct Data;

struct BoosterData
{
    Point pos;
    bool active = false;
    float spawnTimer = 0.0f;
    float spawnInterval = 10.0f; // 場上沒有時，每 10 秒生成一次
    float lifeTimer = 0.0f;
    float lifeDuration = 7.0f;   // 場上存在 7 秒，沒吃到就消失
};

void BoosterReset(Data* data);
void BoosterSpawn(Data* data);
void BoosterUpdate(Data* data);
bool BoosterCheckEat(Data* data, Point nextHead);
void BoosterDraw(Data* data);