
#include "raylib.h"
#include "color.h"
//#include "RSCManager.h"

constexpr int SNAKE_TEXTURE_COUNT = 5;
std::array<Texture2D, SNAKE_TEXTURE_COUNT> snake_img; //array for snake body img

void LoadSnakeTextures() //Load all snake body variant img
{
    for (int i = 0; i < SNAKE_TEXTURE_COUNT; i++)
    {
        const char* path = TextFormat(IMG_DIR "/snake/snake_%d.png", i+1);
        snake_img[i] = LoadTexture(path);
    }
}
void UnloadSnakeTextures()
{
    for (Texture2D texture : snake_img)
    {
        UnloadTexture(texture);
    }
}

int main()
{
    // 初始化視窗
    float screen_w = 960;
    float screen_h = 540;
    InitWindow(screen_w, screen_h, "Texture Test");
    SetTargetFPS(60);

    // 載入蛇節圖片
    Texture2D snake_head = LoadTexture(IMG_DIR "/snake/snake_head.png");
    Texture2D snake_body = LoadTexture(IMG_DIR "/snake/snake_body.png");
    LoadSnakeTextures();
    Texture2D snake_tail = LoadTexture(IMG_DIR "/snake/snake_tail.png");
    Texture2D start = LoadTexture(IMG_DIR "/ui/start_0.png");
    Texture2D test = LoadTexture(IMG_DIR "/boss/cthulhu/altar.png");

    // 確認圖片是否成功載入
    if (test.id == 0 )
    {
        TraceLog(LOG_ERROR, "Failed to load texture!");
        CloseWindow();
        return 1;
    }

    // 遊戲主迴圈
    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Grey[0]);

        //DrawText("Texture Test :D", 450, 250, 30, Grey[5]);
        //DrawLineEx({234, 0}, {234, screen_h }, 6.0f, Grey[2]);

        //inner gird
        /*int a=20;
        int b=480/a;
        for(int i=1;i<a;i++)
        {
            DrawRectangle(240+b*i-1, 30, 2, 480, Grey[1]);
            DrawRectangle(240, 30+b*i-1, 480, 2, Grey[1]);
        }
        //outer grid
        DrawRectangle(236, 26, 4, 488, Grey[2]);
        DrawRectangle(236, 26, 488, 4, Grey[2]);
        DrawRectangle(720, 26, 4, 488, Grey[2]);
        DrawRectangle(236, 510, 488, 4, Grey[2]);*/


        // draw snake 
        /*
        DrawTextureEx(snake_head, Vector2{50, 150}, 0.0f, 1.0f, WHITE);
        for(int i=0;i<3;i++)
        {
            DrawTextureEx(snake_body, Vector2{74+24*i, 150}, 0.0f, 1.0f, WHITE);
        }
        
        for(int i=0;i<4;i++)
        {
            DrawTextureEx(snake_img[i], Vector2{70+20*i, 150}, 0.0f, 1.0f, WHITE);
        }
        DrawTextureEx(snake_tail, Vector2{146, 150}, 0.0f, 1.0f, WHITE);
        DrawTextureEx(start, Vector2{500, 150}, 0.0f, 1.0f, WHITE); 
        

        DrawTextureEx(snake, Vector2{200, 150}, 0.0f, 1.5f, WHITE);
        DrawTextureEx(snake, Vector2{400, 150}, 0.0f, 2.0f, WHITE);
        DrawTextureEx(snake, Vector2{600, 150}, 0.0f, 2.5f, WHITE);*/

        DrawTexture(test, 480, 270, WHITE);

        EndDrawing();
    }

    // 釋放資源
    UnloadTexture(snake_head);
    UnloadSnakeTextures();
    UnloadTexture(snake_tail);
    UnloadTexture(start);
    
    UnloadTexture(test);

    CloseWindow();

    return 0;
}
