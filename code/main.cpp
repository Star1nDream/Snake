
#include "raylib.h"
#include "color.h"

int main()
{
    const int screenWidth = 960;
    const int screenHeight = 540;

    InitWindow(screenWidth, screenHeight, "Snake");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Grey[0]);

        DrawText(":D", 450, 250, 30, Grey[6]);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
