#pragma once
#include "raylib.h"
#include <string>
// Texture declarations
#define SNAKE_TEXTURE_COUNT 5

struct RscData
{
    // snake
    Texture2D snake_img[SNAKE_TEXTURE_COUNT]; //currently not used
    Texture2D snake_head;
    Texture2D snake_body;
    Texture2D snake_tail;
    Texture2D snake_turn_left, snake_turn_right;

    //boss
    Texture2D lachesis, lachesis_skill;
    Texture lachesis_select;
    Texture2D cthulhu, cthulhu_skill;
    Texture2D altar, altar_p, windup;
    Texture2D eye, fog;
    Texture2D floor[6], skull[4];

    //uis
    Texture2D start_img[2];
    Texture2D quit_img[2];
    Texture2D resume_img[2];
    Texture2D retry_img[2];
    Texture2D apple_big_img;
    Texture2D set;
    Image icon; 

    //food
    Texture2D apple;
    Texture2D fast, sub, shield;

    //bgms
    Music bgm_1;

    //fonts
    Font pixeloid;
    Font alagard;
};



// Resource functions
int LoadAndCheck(Texture2D* texture, const char* path);
int LoadSnakeTextures(RscData* rsc);
void UnloadSnakeTextures(RscData* rsc);
int Load(RscData* rsc);
void Unload(RscData* rsc);
