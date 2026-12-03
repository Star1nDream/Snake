#include "raylib.h"
#include "menu.h"
#include "color.h"
#include "map.h"
#include <vector>

using namespace std;

// 格子座標結構（範圍為 x: 0 ~ w-1, y: 0 ~ h-1）
struct Point {
    int x, y;
};

enum Direction { UP, DOWN, LEFT, RIGHT };

// 遊戲狀態變數
bool gameOver = false;
Direction dir = UP;         // 蛇上一次實際移動的方向
Direction nextDir = UP;     // 玩家剛按下的新方向（避免單幀內連按兩鍵造成原地 180 度自撞）
vector<Point> snake;        // snake[0] 為蛇頭

float moveTimer = 0.0f;     // 移動計時器
const float MOVE_INTERVAL = 0.15f; // 每 0.15 秒移動一格（取代原本的 Sleep(150)）



// 初始化蛇的位置（可在進入遊戲畫面時呼叫一次）
void SnakeSetup()
{
    int w = GetArenaWidth();
    int h = GetArenaHeight();

    gameOver = false;
    dir = UP;
    nextDir = UP;
    moveTimer = 0.0f;
    snake.clear();

    // 在地圖中央初始化 5 節身體
    int startX = w / 2;
    int startY = h / 2;
    for (int i = 0; i < 5; i++)
    {
        snake.push_back({startX, startY + i});
    }
}

// 讀取鍵盤輸入（支援 WASD 與方向鍵，取代 _kbhit / _getch）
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
    if (gameOver) return;

    // 累加經過的時間，還沒到移動間隔就不移動
    moveTimer += GetFrameTime();
    if (moveTimer < MOVE_INTERVAL) return;
    moveTimer = 0.0f;

    // 套用玩家輸入的新方向
    dir = nextDir;

    int w = GetArenaWidth();
    int h = GetArenaHeight();

    // 1. 計算下一步蛇頭的格子座標
    Point nextHead = snake[0];
    switch (dir)
    {
        case UP:    nextHead.y--; break;
        case DOWN:  nextHead.y++; break;
        case LEFT:  nextHead.x--; break;
        case RIGHT: nextHead.x++; break;
    }

    // 2. 撞牆判定（對齊 MapDraw 的 w * h 邊界）
    if (nextHead.x < 0 || nextHead.x >= w ||
        nextHead.y < 0 || nextHead.y >= h)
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

// 繪製蛇身（把格子座標轉成螢幕像素座標，畫在 MapDraw 的格子內）
void SnakeDraw()
{
    int w = GetArenaWidth();
    int h = GetArenaHeight();

    // 計算整個地圖左上角的像素基準點
    int originX = 480 - GRID * w / 2;
    int originY = 270 - GRID * h / 2;

    for (size_t i = 0; i < snake.size(); i++)
    {
        // +1 與 GRID - 2 讓蛇身剛好嵌在 2px 的灰色格線內，不會蓋掉格線
        int px = originX + snake[i].x * GRID + 1;
        int py = originY + snake[i].y * GRID + 1;

        // 蛇頭與身體區分顏色（可改成你 color.h 內定義的色票）
        Color partColor = (i == 0) ? DARKGREEN : GREEN;
        DrawRectangle(px, py, GRID - 2, GRID - 2, partColor);
    }
}

// 主程式整合範例（如果你已經有 main.cpp 負責切換選單，只需把裡面呼叫順序接進遊戲狀態即可）
int main()
{
    InitWindow(960, 540, "Snake Game");
    SetTargetFPS(60);

    SnakeSetup();

    while (!WindowShouldClose())
    {
        // 1. 處理輸入與邏輯更新
        if (!gameOver)
        {
            SnakeInput();
            SnakeLogic();
        }
        else if (IsKeyPressed(KEY_R))
        {
            SnakeSetup(); // 死掉後按 R 鍵重新開始
        }

        // 2. 開始繪製畫面
        BeginDrawing();
        ClearBackground(RAYWHITE); // 背景色可改成你 color.h 裡的顏色

        MapDraw();    // 先畫地圖格線與外牆
        SnakeDraw();  // 再畫蛇

        if (gameOver)
        {
            DrawText("GAME OVER - Press R to Restart", 290, 20, 24, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}