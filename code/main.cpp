
#include "raylib.h"
#include "color.h"
#include "RSCManager.h"
#include "menu.h"
#include "flow.h"
#include "render.h"
#include "snake.h"
#include "map.h"
#include "data.h"


int main()
{
    // innit window
    float screen_w = 960;
    float screen_h = 540;
    InitWindow(screen_w, screen_h, "Snake");
    SetTargetFPS(60);
    InitAudioDevice();

    //declaration
    Data data;

    //Load
    if(Load(&data.rsc))
    {
        return 1;
    }
    SetWindowIcon(data.rsc.icon);

    //lovely innit
    FlowInit(&data.flow);
    UIInnit(&data);
    MusicInnit(&data.rsc);
    
    // main game loop
    while (!WindowShouldClose())
    {
        FlowUpdate(&data);
        MusicUpdate(&data);

        BeginDrawing();
        ClearBackground(Grey[0]);
        Render(&data);

        EndDrawing();
    }

    // unload
    Unload(&data.rsc);

    CloseAudioDevice();
    CloseWindow();

    return 0;
}
