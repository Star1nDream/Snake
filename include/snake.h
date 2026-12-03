#pragma once
#include <vector>

struct Point {
    int x, y;
};

enum Direction { UP, DOWN, LEFT, RIGHT };

extern bool gameOver;
extern Direction dir;
extern Direction nextDir;
extern std::vector<Point> snake;
extern float moveTimer;

void SnakeSetup(int mapSize);
void SnakeInput();
void SnakeLogic();
void SnakeDraw(int screenWidth, int screenHeight);