//#include "raylib.h"
//#include "color.h"
#include "RSCManager.h"

//declare img
//#define SNAKE_TEXTURE_COUNT 5
Texture2D snake_img[SNAKE_TEXTURE_COUNT]; //array for snake body img
Texture2D snake_head;
Texture2D snake_body;
Texture2D snake_tail;
Texture2D start_img[2];
Texture2D apple_big_img;
Texture2D apple;
Image icon;
//Font
Font pixeloid;

int LoadAndCheck(Texture2D* texture, const char* path)
{
    *texture = LoadTexture(path);

    if (texture->id == 0)
    {
        TraceLog(LOG_ERROR, "Failed to load texture: %s", path);
        return 0;
    }

    return 1;
}

int LoadSnakeTextures() //Load all snake body variant img
{
    int l=1;
    for (int i = 0; i < SNAKE_TEXTURE_COUNT; i++)
    {
        const char* path = TextFormat(IMG_DIR "/snake/snake_%d.png", i+1);
        l*=LoadAndCheck(&snake_img[i],path);
    }
    return l;
}
void UnloadSnakeTextures()
{
    for (Texture2D texture : snake_img)
    {
        UnloadTexture(texture);
    }
}


//Function
int Load()
{
    int l=1; //check if any load failed
    l*=LoadAndCheck(&snake_head, IMG_DIR "/snake/snake_head.png");
    l*=LoadAndCheck(&snake_body, IMG_DIR "/snake/snake_body.png");
    //l*=LoadSnakeTextures();
    l*=LoadAndCheck(&snake_tail, IMG_DIR "/snake/snake_tail.png");
    for(int i=0;i<2;i++)
    {
        l*=LoadAndCheck(&start_img[i], TextFormat(IMG_DIR "/ui/start_%d.png",i));
    }
    l*=LoadAndCheck(&apple_big_img, IMG_DIR "/ui/apple_big.png");
    l*=LoadAndCheck(&apple, IMG_DIR "/food/apple.png");
    icon =LoadImage(IMG_DIR "/food/apple.png");

    pixeloid = LoadFont(FONT_DIR "/pixeloid_sans/PixeloidSans.ttf");
    l*=pixeloid.texture.id;
    
    if(!l)
    {
        TraceLog(LOG_ERROR, "Failed to load some texture!");
        CloseWindow();
        return 1;
    }
    return 0;
}

void Unload()
{
    UnloadTexture(snake_head);
    UnloadTexture(snake_body);
    //UnloadSnakeTextures();
    UnloadTexture(snake_tail);
    for (Texture2D texture : start_img)
    {
        UnloadTexture(texture);
    }
    UnloadTexture(apple_big_img);
    UnloadTexture(apple);
    UnloadImage(icon);
    UnloadFont(pixeloid);
}