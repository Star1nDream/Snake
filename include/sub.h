#pragma once
#include "raylib.h"
#include "snake.h"

struct Data;

struct SubData
{
    Point pos;
    bool active = false;
    float spawnTimer = 0.0f;
    float spawnInterval = 14.0f; // 場上沒有時，每 14 秒生成一次
    float lifeTimer = 0.0f;
    float lifeDuration = 8.0f;   // 場上存在 8 秒，沒吃到就消失
    int shrinkAmount = 2;        // 每次吃到減少幾節身體
    int minLength = 3;           // 保底最少保留節數（避免頭尾判斷出錯）
};

void SubReset(Data* data);
void SubSpawn(Data* data);
void SubUpdate(Data* data);
bool SubCheckEat(Data* data, Point nextHead);
void SubApplyEffect(Data* data);
void SubDraw(Data* data);