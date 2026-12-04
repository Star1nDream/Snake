#pragma once
#include "raylib.h"
// Texture declarations
#define SNAKE_TEXTURE_COUNT 5

struct RscData
{
    Texture2D snake_img[SNAKE_TEXTURE_COUNT];
    Texture2D snake_head;
    Texture2D snake_body;
    Texture2D snake_tail;
    Texture2D snake_turn_left, snake_turn_right;
    Texture2D start_img[2];
    Texture2D quit_img[2];
    Texture2D resume_img[2];
    Texture2D retry_img[2];
    Texture2D apple_big_img;
    Texture2D apple;
    Texture2D set;
    Image icon; 

    Music bgm_1;

    Font pixeloid;
    Font alagard;
};



// Resource functions
int LoadAndCheck(Texture2D* texture, const char* path);
int LoadSnakeTextures(RscData* rsc);
void UnloadSnakeTextures(RscData* rsc);
int Load(RscData* rsc);
void Unload(RscData* rsc);
