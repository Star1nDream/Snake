#pragma once
#include "raylib.h"
// Texture declarations
#define SNAKE_TEXTURE_COUNT 5
extern Texture2D snake_img[SNAKE_TEXTURE_COUNT];
extern Texture2D snake_head;
extern Texture2D snake_body;
extern Texture2D snake_tail;
extern Texture2D startbt[2];

extern Font pixeloid;

// Resource functions
int LoadAndCheck(Texture2D* texture, const char* path);
int LoadSnakeTextures();
void UnloadSnakeTextures();
int Load();
void Unload();
