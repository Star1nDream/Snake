
#include "raylib.h"
#include "color.h"
#include "RSCManager.h"
#include "menu.h"
#include "flow.h"
#include "render.h"
#include "snake.h"
#include "map.h"


int main()
{
    // innit window
    float screen_w = 960;
    float screen_h = 540;
    InitWindow(screen_w, screen_h, "Snake");
    SetTargetFPS(60);

    //cant use global variables in sub files so here comes the long @$$ declaration
    FlowData flow;
    MapData map;

    //Load
    if(Load())
    {
        return 1;
    }
    SetWindowIcon(icon);

    //lovely innit
    FlowInit(&flow);
    UIInnit();
    SnakeSetup();

    // main game loop
    while (!WindowShouldClose())
    {
        FlowUpdate(&flow, &map);

        BeginDrawing();
        ClearBackground(Grey[0]);
        Render(&flow, &map);

        EndDrawing();
    }

    // unload
    Unload();

    CloseWindow();

    return 0;
}
