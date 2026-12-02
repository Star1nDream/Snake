#pragma once
#include "raylib.h"
// Texture declarations
#define SNAKE_TEXTURE_COUNT 5

extern Texture2D snake_img[SNAKE_TEXTURE_COUNT];
extern Texture2D snake_head;
extern Texture2D snake_body;
extern Texture2D snake_tail;
extern Texture2D start_img[2];
extern Texture2D apple_big_img;
extern Texture2D apple;
extern Image icon; 

extern Font pixeloid;

// Resource functions
int LoadAndCheck(Texture2D* texture, const char* path);
int LoadSnakeTextures();
void UnloadSnakeTextures();
int Load();
void Unload();
