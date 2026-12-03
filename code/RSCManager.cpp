//#include "raylib.h"
//#include "color.h"
#include "RSCManager.h"

//declare img
//#define SNAKE_TEXTURE_COUNT 5
/*Texture2D snake_img[SNAKE_TEXTURE_COUNT]; //array for snake body img
Texture2D snake_head;
Texture2D snake_body;
Texture2D snake_tail; 
Texture2D start_img[2];
Texture2D apple_big_img;
Texture2D apple;
Image icon;
//Font
Font pixeloid;*/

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

int LoadSnakeTextures(RscData* rsc) //Load all snake body variant img
{
    int l=1;
    for (int i = 0; i < SNAKE_TEXTURE_COUNT; i++)
    {
        const char* path = TextFormat(IMG_DIR "/snake/snake_%d.png", i+1);
        l*=LoadAndCheck(&rsc->snake_img[i],path);
    }
    return l;
}
void UnloadSnakeTextures(RscData* rsc)
{
    for (Texture2D texture : rsc->snake_img)
    {
        UnloadTexture(texture);
    }
}


//Function
int Load(RscData* rsc)
{
    int l=1; //check if any load failed
    l*=LoadAndCheck(&rsc->snake_head, IMG_DIR "/snake/snake_head.png");
    l*=LoadAndCheck(&rsc->snake_body, IMG_DIR "/snake/snake_body.png");
    //l*=LoadSnakeTextures();
    l*=LoadAndCheck(&rsc->snake_tail, IMG_DIR "/snake/snake_tail.png");
    for(int i=0;i<2;i++)
    {
        l*=LoadAndCheck(&rsc->start_img[i], TextFormat(IMG_DIR "/ui/start_%d.png",i));
    }
    l*=LoadAndCheck(&rsc->apple_big_img, IMG_DIR "/ui/apple_big.png");
    l*=LoadAndCheck(&rsc->apple, IMG_DIR "/food/apple.png");
    rsc->icon =LoadImage(IMG_DIR "/food/apple.png");

    rsc->pixeloid = LoadFont(FONT_DIR "/pixeloid_sans/PixeloidSans.ttf");
    l*=rsc->pixeloid.texture.id;
    
    if(!l)
    {
        TraceLog(LOG_ERROR, "Failed to load some texture!");
        CloseWindow();
        return 1;
    }
    return 0;
}

void Unload(RscData* rsc)
{
    UnloadTexture(rsc->snake_head);
    UnloadTexture(rsc->snake_body);
    //UnloadSnakeTextures();
    UnloadTexture(rsc->snake_tail);
    for (Texture2D texture : rsc->start_img)
    {
        UnloadTexture(texture);
    }
    UnloadTexture(rsc->apple_big_img);
    UnloadTexture(rsc->apple);
    UnloadImage(rsc->icon);
    UnloadFont(rsc->pixeloid);
}