//#include "raylib.h"
//#include "color.h"
#include "RSCManager.h"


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

int LoadMultiTexture(Texture2D* texture, const std::string& path, int n)
{
    int l=1;
    for(int i=0; i<n; i++)
    {
        std::string fullpath = path + std::to_string(i) + ".png" ;
        l *= LoadAndCheck(texture+i, fullpath.c_str());
    }
    return l;
}

void UnloadMultiTexture(Texture2D* texture, int n)
{
    for(int i = 0; i < n; i++)
    {
        if(texture[i].id != 0)
        {
            UnloadTexture(texture[i]);
            texture[i] = {};
        }
    }
}


//Function
int Load(RscData* rsc)
{
    int l=1; //check if any load failed

    //snake
    l*=LoadAndCheck(&rsc->snake_head, IMG_DIR "/snake/snake_head.png");
    l*=LoadAndCheck(&rsc->snake_body, IMG_DIR "/snake/snake_body.png");
        //l*=LoadSnakeTextures();
    l*=LoadAndCheck(&rsc->snake_turn_left, IMG_DIR "/snake/snake_turn_left.png");
    l*=LoadAndCheck(&rsc->snake_turn_right, IMG_DIR "/snake/snake_turn_right.png");
    l*=LoadAndCheck(&rsc->snake_tail, IMG_DIR "/snake/snake_tail.png");

    //uis
    for(int i=0;i<2;i++)
    {
        l*=LoadAndCheck(&rsc->start_img[i], TextFormat(IMG_DIR "/ui/start_%d.png",i));
        l*=LoadAndCheck(&rsc->quit_img[i], TextFormat(IMG_DIR "/ui/quit_%d.png",i));
        l*=LoadAndCheck(&rsc->resume_img[i], TextFormat(IMG_DIR "/ui/resume_%d.png",i));
        l*=LoadAndCheck(&rsc->retry_img[i], TextFormat(IMG_DIR "/ui/retry_%d.png",i));
    }
    l*=LoadAndCheck(&rsc->apple_big_img, IMG_DIR "/ui/apple_big.png");
    l*=LoadAndCheck(&rsc->set, IMG_DIR "/ui/gear.png");
    rsc->icon =LoadImage(IMG_DIR "/food/apple.png");

    //foods
    l*=LoadAndCheck(&rsc->apple, IMG_DIR "/food/apple.png");
    l*=LoadAndCheck(&rsc->fast, IMG_DIR "/food/fast.png");
    l*=LoadAndCheck(&rsc->sub, IMG_DIR "/food/sub.png");
    l*=LoadAndCheck(&rsc->shield, IMG_DIR "/food/shield.png");

    //boss
    l*=LoadAndCheck(&rsc->lachesis, IMG_DIR "/boss/lachesis/lachesis.png");
    l*=LoadAndCheck(&rsc->lachesis_skill, IMG_DIR "/boss/lachesis/lachesis_skill.png");
    l*=LoadAndCheck(&rsc->lachesis_select, IMG_DIR "/boss/lachesis/lachesis_select.png");

    l*=LoadAndCheck(&rsc->cthulhu, IMG_DIR "/boss/cthulhu/cthulhu.png");
    l*=LoadAndCheck(&rsc->cthulhu_skill, IMG_DIR "/boss/cthulhu/cthulhu_skill.png");
    l*=LoadAndCheck(&rsc->altar, IMG_DIR "/boss/cthulhu/altar.png");
    l*=LoadAndCheck(&rsc->altar_p, IMG_DIR "/boss/cthulhu/altar_p.png");
    l*=LoadAndCheck(&rsc->windup, IMG_DIR "/boss/cthulhu/windup.png");
    l*=LoadAndCheck(&rsc->eye, IMG_DIR "/boss/cthulhu/eye.png");
    l*=LoadAndCheck(&rsc->fog, IMG_DIR "/boss/cthulhu/fog.png");
    l*= LoadMultiTexture(rsc->floor, IMG_DIR "/boss/cthulhu/floor_", 6);
    l*= LoadMultiTexture(rsc->skull, IMG_DIR "/boss/cthulhu/skull_", 4);

    //bgms
    rsc ->bgm_1 = LoadMusicStream(ADO_DIR "/bgm/006-Lab.wav");

    //fonts
    rsc->pixeloid = LoadFont(FONT_DIR "/pixeloid_sans/PixeloidSans.ttf");
    rsc->alagard = LoadFont(FONT_DIR "/alagard.ttf");
    l*=rsc->pixeloid.texture.id;
    l*=rsc->alagard.texture.id;
    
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
    //snake
    UnloadTexture(rsc->snake_head);
    UnloadTexture(rsc->snake_body);
    UnloadTexture(rsc->snake_turn_left);
    UnloadTexture(rsc->snake_turn_right);
        //UnloadSnakeTextures();
    UnloadTexture(rsc->snake_tail);

    //uis
    for (Texture2D texture : rsc->start_img)
    {
        UnloadTexture(texture);
    }
    for (Texture2D texture : rsc->quit_img)
    {
        UnloadTexture(texture);
    }
    for (Texture2D texture : rsc->resume_img)
    {
        UnloadTexture(texture);
    }
    for (Texture2D texture : rsc->retry_img)
    {
        UnloadTexture(texture);
    }
    UnloadTexture(rsc->apple_big_img);
    UnloadTexture(rsc->set);
    UnloadImage(rsc->icon);

    //foods
    UnloadTexture(rsc->apple);
    UnloadTexture(rsc->fast);
    UnloadTexture(rsc->sub);
    UnloadTexture(rsc->shield);

    //boss
    UnloadTexture(rsc->lachesis);
    UnloadTexture(rsc->lachesis_select);
    UnloadTexture(rsc->lachesis_skill);

    UnloadTexture(rsc->cthulhu);
    UnloadTexture(rsc->cthulhu_skill);
    UnloadTexture(rsc->altar);
    UnloadTexture(rsc->altar_p);
    UnloadTexture(rsc->windup);
    UnloadTexture(rsc->eye);
    UnloadTexture(rsc->fog);
    UnloadMultiTexture(rsc->floor, 6);
    UnloadMultiTexture(rsc->skull, 4);

    //bgms
    UnloadMusicStream(rsc->bgm_1);

    //fonta
    UnloadFont(rsc->pixeloid);
    UnloadFont(rsc->alagard);
}