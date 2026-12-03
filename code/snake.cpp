#include "snake.h"
#include "menu.h"
#include "map.h"
#include "data.h"

using namespace std;

// 遊戲狀態變數
/*bool gameOver = false;
Direction dir = UP;
Direction nextDir = UP;
vector<Point> snake;*/



// 初始化蛇的位置（mapSize 請傳入格子數：10、15 或 20）
void SnakeSetup(Data* data)
{
    data->snake.gameOver = false;
    data->snake.dir = UP;
    data->snake.nextDir = UP;
    data->snake.moveTimer = 0.0f;
    data->snake.MOVE_INTERVAL=0.15f;
    data->snake.snake.clear();

    // 在地圖中央初始化 5 節身體（頭朝上、身體往下）
    int startX = data->menu.arenaWidth / 2;
    int startY = data->menu.arenaHeight/ 2+1;
    for (int i = 0; i < 5; i++)
    {
        data->snake.snake.push_back({startX, startY-(i==0)});
    }
}

// 讀取鍵盤輸入（支援 WASD 與方向鍵）
void SnakeInput(SnakeData* snake)
{
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && snake->dir != DOWN)
        snake->nextDir = UP;
    else if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && snake->dir != UP)
        snake->nextDir = DOWN;
    else if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) && snake->dir != RIGHT)
        snake->nextDir = LEFT;
    else if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && snake->dir != LEFT)
        snake->nextDir = RIGHT;
}

// 更新蛇的移動與碰撞邏輯
void SnakeLogic(Data* data)
{
    if (data->snake.gameOver || data->snake.snake.empty()) return; // game over'd

    data->snake.moveTimer += GetFrameTime(); //or else add game time
    if (data->snake.moveTimer < data->snake.MOVE_INTERVAL) return; //not yet to move
    data->snake.moveTimer -= data->snake.MOVE_INTERVAL; //reset timer

    data->snake.dir = data->snake.nextDir;

    // 1. 計算下一步蛇頭的格子座標
    Point nextHead = data->snake.snake[0];
    switch (data->snake.dir)
    {
        case UP:    nextHead.y--; break;
        case DOWN:  nextHead.y++; break;
        case LEFT:  nextHead.x--; break;
        case RIGHT: nextHead.x++; break;
    }

    // 2. 撞牆判定
    if (nextHead.x < 0 || nextHead.x >= data->menu.arenaWidth ||
        nextHead.y < 0 || nextHead.y >= data->menu.arenaHeight)
    {
        data->snake.gameOver = true;
        return;
    }

    // 3. 撞到自己判定（不含最後一節即將移開的尾巴）
    for (size_t i = 0; i < data->snake.snake.size() - 1; i++)
    {
        if (data->snake.snake[i].x == nextHead.x && data->snake.snake[i].y == nextHead.y)
        {
            data->snake.gameOver = true;
            return;
        }
    }

    // 4. 頭增尾刪：完成移動
    data->snake.snake.insert(data->snake.snake.begin(), nextHead); //queue-ish
    data->snake.snake.pop_back();
}

// 繪製蛇身
void SnakeDraw(Data* data)
{
    /*int cell = map::CELL_SIZE;
    int mapPixelSize = currentMapSize * cell;

    // 計算地圖左上角像素基準點（假設地圖置中）
    int originX = (screenWidth - mapPixelSize) / 2;
    int originY = (screenHeight - mapPixelSize) / 2;*/

    for (size_t i = 0; i < data->snake.snake.size(); i++)
    {
        int px = data->map.map_x + data->snake.snake[i].x * GRID + 1;
        int py = data->map.map_y + data->snake.snake[i].y * GRID + 1;

        Color partColor = (i == 0) ? DARKGREEN : GREEN;
        DrawRectangle(px, py, GRID - 2, GRID - 2, partColor);
    }
}