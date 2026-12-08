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
};


void SnakeSetup(Data* data);
void SnakeInput(SnakeData* snake);
void SnakeLogic(Data* data);
bool GetGameOver(SnakeData* snake);

Texture2D SnakeTextureDecide(int t, Data* data);
float SnakeTurnDecide(int t, SnakeData* snake);
void SnakeDraw(Data* data);
bool SnakeDTimeUpdate(SnakeData* snake);