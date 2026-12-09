#pragma once
#include <vector>
#include "raylib.h"

#define DeathAniTime 0.75

struct Data;

struct Point {
    int x, y;
};

enum Direction { UP, DOWN, LEFT, RIGHT };

struct SnakeData
{
    bool gameOver;
    Direction dir;
    Direction nextDir;
    std::vector<Point> snake;
    float moveTimer;
    float MOVE_INTERVAL;
    float DeathTimer;

    float boostTimer; // speed boost timer
    float boostDuration; // speed boost duration
    float boostFactor;   // 移動間隔倍率(越小越快)

    int shieldCount; // 無敵盾牌數量
    float invincibleTimer; // 無敵時間倒數(>0 表示無敵中)
    float invincibleDuration; // 無敵秒數
};


void SnakeSetup(Data* data);
void SnakeInput(SnakeData* snake);
void SnakeLogic(Data* data);
bool GetGameOver(SnakeData* snake);

Texture2D SnakeTextureDecide(int t, Data* data);
float SnakeTurnDecide(int t, SnakeData* snake);
void SnakeDraw(Data* data);
bool SnakeDTimeUpdate(SnakeData* snake);