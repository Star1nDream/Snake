#pragma once
#include "raylib.h"
#include "snake.h"

struct Data;

struct ShieldData
{
    Point pos;
    bool active = false;
    float spawnTimer = 0.0f;
    float spawnInterval = 12.0f; // 場上沒盾牌時，每 12 秒生成一次
    float lifeTimer = 0.0f;
    float lifeDuration = 8.0f;   // 場上存在 8 秒，沒吃到會消失
};

void ShieldReset(Data* data);
void ShieldSpawn(Data* data);
void ShieldUpdate(Data* data);
bool ShieldCheckEat(Data* data, Point nextHead);
void ShieldDraw(Data* data);
void ShieldHUDDraw(Data* data);