#include "cthulhu.h"
#include "data.h"
#include <math.h>

Cthulhu::Cthulhu(Data* data)

{
    this->data= data;
}

void Cthulhu::Innit()
{
    TraceLog(LOG_INFO, "Cthulhu innit");
    
    for(int i=0;i<4;i++)
    {
        altar_cord[i]={-1, -1};
    }
    for(int i=0;i<20;i++)
    {
        for(int j=0;j<20;j++)
        {
            fogMap[i][j] = false; 
        }
    }
    exit_index = -1;
    rotate = 0;
    pass_count = 0;
    fail_count = 0;
    stage = GEN;
    windupTimer = 1;
    fogTimer = 0;
    fog_rad = 18;
    eye_pos = {-1, -1};
    eye_gen();
   
    DialogueShow(data, lines[GetRandomValue(0, 2)], 3);
}

void Cthulhu::gen_innit()
{
    exit_index = -1;
    windupTimer = 1;
    for(int i=0;i<4;i++)
    {
        for(int i=0;i<4;i++)
        {
            for(int j=0;j<2;j++)
            {
                for(int k=0;k<2;k++)
                {
                    data->map.ocupy[altar_cord[i].x + j][altar_cord[i].y + k] = false;
                }
            }
        }
        altar_cord[i]={-1, -1};
    }
}

void Cthulhu::wallfy()
{
    for(int i=0;i<4;i++)
    {
        if(i != exit_index)
        {
            for(int j=0;j<2;j++)
            {
                for(int k=0;k<2;k++)
                {
                    data->map.wall[altar_cord[i].x + j][altar_cord[i].y + k] = true;
                }
            }
        }
    }
}

void Cthulhu::altar_apply()
{
    for(int i=0;i<4;i++)
    {
        for(int j=0;j<2;j++)
        {
            for(int k=0;k<2;k++)
            {
                data->map.ocupy[altar_cord[i].x + j][altar_cord[i].y + k] = true;
            }
        }
    }
}

void Cthulhu::offset(int index)
{
    rotate = 0;
    int t = GetRandomValue(1,3);
    int ox = GetRandomValue(-2,2);
    int oy = GetRandomValue(-2,2);
    switch (t)
    {
        case 1:
        {
            altar_cord[index].x += ox;
            if(ox == 0)
            {
                rotate = 1;
            }
            break;
        }
        case 2:
        {
            altar_cord[index].y += oy;
            if(oy == 0)
            {
                rotate = 1;
            }
            break;
        }
        case 3:
        {
            altar_cord[index].x += ox;
            altar_cord[index].y += oy;
            if(ox == 0 || oy == 0)
            {
                rotate = 1;
            }
            break;
        }
    }
    return;
}

bool Cthulhu::altar_cal()
{
    for(int i=0;i<4;i++)
    {
        //TraceLog(LOG_INFO, TextFormat("[%d, %d]", altar_cord[i].x, altar_cord[i].y));
        for(int j=0;j<2;j++)
        {
            for(int k=0;k<2;k++)
            {
                if(altar_cord[i].x+j < 0 || altar_cord[i].x+j > 19 || altar_cord[i].y+k < 0 || altar_cord[i].y+k > 19)
                {
                    TraceLog(LOG_INFO, "GEN_FAILED");
                    return 0;
                }
                else if(data->map.ocupy[altar_cord[i].x+j][altar_cord[i].y+k])
                {
                    TraceLog(LOG_INFO, "GEN_FAILED");
                    return 0;
                }
            }
        }
    }
    TraceLog(LOG_INFO, "GEN_SUCCESSED");
    return 1;
}

void Cthulhu::altar_gen()
{
    exit_index = GetRandomValue(0,3);
    int r = GetRandomValue(2,6);
    int t = GetRandomValue(1,2);
    switch (t)
    {
        case 1:
        {
            for(int i=0;i<4;i++)
            {
                altar_cord[i]={(CrossMap[i].x + (int)roundf(cos(i*PI/2)*r)), (CrossMap[i].y - (int)roundf(sin(i*PI/2)*r))};
                if(i == exit_index)
                {
                    offset(i);
                }
            }
            break;
        }
        case 2:
        {
            for(int i=0;i<4;i++)
            {
                altar_cord[i]={(XMap[i].x + (int)roundf(sqrt(2)*sin((2*i+1)*PI/4)*r)), (XMap[i].y + (int)roundf(sqrt(2)*cos((2*i+1)*PI/4)*r))};
                if(i == exit_index)
                {
                    offset(i);
                }
            }
            break;
        }
    }

}

void Cthulhu::altar_detect()
{
    for(int i=0;i<4;i++)
    {
        for(int j=0;j<2;j++)
        {
            for(int k=0;k<2;k++)
            {
                if (data->snake.snake[0].x == altar_cord[i].x + j && data->snake.snake[0].y == altar_cord[i].y + k)
                {
                    if (i == exit_index)
                    {
                        pass_count++;
                        TraceLog(LOG_INFO, TextFormat("Exit (%d)", pass_count));
                        stage = GEN;
                        gen_innit();
                    }
                    else
                    {
                        fail_count++;
                        TraceLog(LOG_INFO, TextFormat("Wrong altar (%d)", fail_count));
                        stage = GEN;
                        gen_innit();
                    }
                }              
            }
        }
    }
}

void Cthulhu::eye_gen()
{
    int x,y;
    while(1)
    {
        x = GetRandomValue(0, 19);
        y = GetRandomValue(0, 19);
        if(data->map.ocupy[x][y] == false)
        {
            eye_pos={x, y};
            data->map.ocupy[x][y] == true;
            break;
        }
    }
}

void Cthulhu::eye_update()
{
    if(data->snake.snake[0].x == eye_pos.x && data->snake.snake[0].y == eye_pos.y)
    {
        if(fog_rad <= 4)
        {
            fog_rad += 2;
        }
        fog_rad += 3;
        data->map.ocupy[eye_pos.x][eye_pos.y] = false;
        eye_gen();
    }
}

void Cthulhu::fogUpdate()
{
    fogTimer += GetFrameTime();
    if(fogTimer >= (fogtimegap - 0.13*pass - fog_rad*0.05) && fog_rad > 4)
    {
        fogTimer -= (fogtimegap - 0.13*pass - fog_rad*0.05);
        fog_rad -=1;
    }
    for(int i=0;i<20;i++)
    {
        for(int j=0;j<20;j++)
        {
            if(abs(data->snake.snake[0].x-i) + abs(data->snake.snake[0].y-j) > fog_rad)
            {
                fogMap[i][j] = true; 
            }
            else
            {
                fogMap[i][j] = false;
            }
            
        }
    }
}

int Cthulhu::Update()
{
    if(pass_count == pass)
    {
        //win=true;
        DialogueShow(data, lines[GetRandomValue(3, 5)], 3);
        return 1;
    }
    if(fail_count == fail)
    {
        TraceLog(LOG_INFO, "failed");
        DialogueShow(data, lines[GetRandomValue(6, 8)], 2);
        return -1;
    }
    while(stage == GEN)
    {
        TraceLog(LOG_INFO, "---GEN---");
        altar_gen();
        if(altar_cal())
        {
            altar_apply();
            stage = WINDUP;
            break;
        }
    }
    if(stage == WINDUP)
    {
        windupTimer -= GetFrameTime();
        if(windupTimer <= 0)
        {
            //wallfy();
            stage = FIND;   
        }
    }
    if(stage == FIND)
    {
        altar_detect();
    } 
    fogUpdate();
    eye_update();
    return 0;
}

void Cthulhu::Draw(Data* data)
{
    DrawTexture(data->rsc.cthulhu_skull[fail_count], 140, 448, WHITE);

    Texture2D sprite;
    sprite = data->rsc.cthulhu;
    DrawTexture(sprite, 748, 20, WHITE);
    for(int i=0;i<4;i++)
    {
        if(stage == WINDUP)
        {
            for(int j=0;j<2;j++)
            {
                for(int k=0;k<2;k++)
                {
                    DrawTexture(data->rsc.cthulhu_windup, data->map.map_x + GRID*(altar_cord[i].x + j), data->map.map_y + GRID*(altar_cord[i].y + k), WHITE);
                }
            }
        }
        else if(stage == FIND)
        {
            if(i == exit_index)
            {
                DrawTexturePro(data->rsc.cthulhu_altar_p, 
                            {0, 0, GRID*2, GRID*2},
                            {data->map.map_x + GRID*altar_cord[i].x + GRID, data->map.map_y + GRID*altar_cord[i].y + GRID, GRID*2, GRID*2},
                            {GRID, GRID},
                            rotate*180,
                            WHITE);
            }
            else
            {
                DrawTexture(data->rsc.cthulhu_altar, data->map.map_x + GRID*altar_cord[i].x, data->map.map_y + GRID*altar_cord[i].y, WHITE);
            }
        }
    }

    if(pass_count < pass)
    {
        for(int i=0;i<20;i++)
        {
            for(int j=0;j<20;j++)
            {
                if(fogMap[i][j])
                {
                    DrawTexture(data->rsc.cthulhu_fog, data->map.map_x + GRID*i, data->map.map_y + GRID*j, WHITE);
                }
            }
        }
        DrawTexture(data->rsc.cthulhu_eye, data->map.map_x + GRID*eye_pos.x, data->map.map_y + GRID*eye_pos.y, WHITE);    
    }
    
}

void Cthulhu::PreDraw(Data* data)
{
    DrawTexture(data->rsc.cthulhu_floor[pass_count], data->map.map_x, data->map.map_y, WHITE);
}