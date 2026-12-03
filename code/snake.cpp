#include "snake.h"
#include "raylib.h"
#include "map.h"

using namespace std;

// 遊戲狀態變數
bool gameOver = false;
Direction dir = UP;
Direction nextDir = UP;
vector<Point> snake;

int currentMapSize = map::MAP_SIZES[1]; // 預設 15x15
float moveTimer = 0.0f;
const float MOVE_INTERVAL = 0.15f;

// 初始化蛇的位置（mapSize 請傳入格子數：10、15 或 20）
void SnakeSetup(int mapSize)
{
    currentMapSize = mapSize;
    gameOver = false;
    dir = UP;
    nextDir = UP;
    moveTimer = 0.0f;
    snake.clear();

    // 在地圖中央初始化 5 節身體（頭朝上、身體往下）
    int startX = currentMapSize / 2;
    int startY = (currentMapSize - 5) / 2;
    for (int i = 0; i < 5; i++)
    {
        snake.push_back({startX, startY + i});
    }
}

// 讀取鍵盤輸入（支援 WASD 與方向鍵）
void SnakeInput()
{
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && dir != DOWN)
        nextDir = UP;
    else if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && dir != UP)
        nextDir = DOWN;
    else if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) && dir != RIGHT)
        nextDir = LEFT;
    else if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && dir != LEFT)
        nextDir = RIGHT;
}

// 更新蛇的移動與碰撞邏輯
void SnakeLogic()
{
    if (gameOver || snake.empty()) return;

    moveTimer += GetFrameTime();
    if (moveTimer < MOVE_INTERVAL) return;
    moveTimer -= MOVE_INTERVAL;

    dir = nextDir;

    // 1. 計算下一步蛇頭的格子座標
    Point nextHead = snake[0];
    switch (dir)
    {
        case UP:    nextHead.y--; break;
        case DOWN:  nextHead.y++; break;
        case LEFT:  nextHead.x--; break;
        case RIGHT: nextHead.x++; break;
    }

    // 2. 撞牆判定
    if (nextHead.x < 0 || nextHead.x >= currentMapSize ||
        nextHead.y < 0 || nextHead.y >= currentMapSize)
    {
        gameOver = true;
        return;
    }

    // 3. 撞到自己判定（不含最後一節即將移開的尾巴）
    for (size_t i = 0; i < snake.size() - 1; i++)
    {
        if (snake[i].x == nextHead.x && snake[i].y == nextHead.y)
        {
            gameOver = true;
            return;
        }
    }

    // 4. 頭增尾刪：完成移動
    snake.insert(snake.begin(), nextHead);
    snake.pop_back();
}

// 繪製蛇身
void SnakeDraw(int screenWidth, int screenHeight)
{
    int cell = map::CELL_SIZE;
    int mapPixelSize = currentMapSize * cell;

    // 計算地圖左上角像素基準點（假設地圖置中）
    int originX = (screenWidth - mapPixelSize) / 2;
    int originY = (screenHeight - mapPixelSize) / 2;

    for (size_t i = 0; i < snake.size(); i++)
    {
        int px = originX + snake[i].x * cell + 1;
        int py = originY + snake[i].y * cell + 1;

        Color partColor = (i == 0) ? DARKGREEN : GREEN;
        DrawRectangle(px, py, cell - 2, cell - 2, partColor);
    }
}