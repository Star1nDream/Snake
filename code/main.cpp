
#include "raylib.h"
#include "color.h"
#include "RSCManager.h"



int main()
{
    // 初始化視窗
    float screen_w = 960;
    float screen_h = 540;
    InitWindow(screen_w, screen_h, "Snake");
    SetTargetFPS(60);

    //Load
    if(Load())
    {
        return 1;
    }

    // 遊戲主迴圈
    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Grey[0]);

        EndDrawing();
    }

    // 釋放資源
    Unload();

    CloseWindow();

    return 0;
}
