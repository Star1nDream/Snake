
#include "raylib.h"
#include "color.h"
#include "RSCManager.h"
#include "menu.h"
#include "flow.h"
#include "render.h"
#include "snake.h"


int main()
{
    // innit window
    float screen_w = 960;
    float screen_h = 540;
    InitWindow(screen_w, screen_h, "Snake");
    SetTargetFPS(60);

    //Load
    if(Load())
    {
        return 1;
    }
    SetWindowIcon(icon);

    //lovely innit
    FlowInit();
    UIInnit();
    SnakeSetup();

    // main game loop
    while (!WindowShouldClose())
    {
        FlowUpdate();

        BeginDrawing();
        ClearBackground(Grey[0]);
        Render();

        EndDrawing();
    }

    // unload
    Unload();

    CloseWindow();

    return 0;
}
