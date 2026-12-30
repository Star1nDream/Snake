#include "pele.h"
#include "data.h"
#include "snake.h"

Pele::Pele(Data* data)
{
    this->data= data;
}

void Pele::Innit()
{
    TraceLog(LOG_INFO, "Pele innit");
    
    crack.clear();
    pass =3;
    pass_count = 0;
    lava_cd = 0;  
    fail=false;
    for(int i=0; i<20; i++)
    {
        lava_row[0][i]= false;
        lava_row[1][i]= false;
    }
    preTimer = 1;
    warning = false;
    lava_gen = false;
    //DialogueShow(data, lines[GetRandomValue(0, 1)], 3);
}


void Pele::LavaGen()
{
    gen_row = -1;
    on_y = 0;
    while(gen_row == -1 || lava_row[on_y][gen_row])
    {
        gen_row = GetRandomValue(1, 18);
        on_y = GetRandomValue(0, 1);
        TraceLog(LOG_INFO, "lava gen try");
    }
    lava_row[on_y][gen_row] = true ;
    dir = GetRandomValue(0, 1);
    on_x = (on_y+1)%2;
    preTimer = 1 ;
    warning = true;
    TraceLog(LOG_INFO, TextFormat("Lava Gen Start [%d, %d, %d]", gen_row, on_y, dir));
}


void Pele::LavaUpdate()
{
    if(warning)
    {
        preTimer -=GetFrameTime();
        if(preTimer <= 0)
        {
            lava_gen = true;
            warning = false;

            crack_data temp;
            temp.pos.x = on_x ? gen_row : 19*!(dir);
            temp.pos.y = on_y ? gen_row : 19*!(dir);
            dir = (dir==0) ? -1 : 1 ;
            temp.timer = 7.5;
            crack.push_back(temp);      
            data->map.wall[crack.back().pos.x][crack.back().pos.y] = true;
            data->map.ocupy[crack.back().pos.x][crack.back().pos.y] = true;
            TraceLog(LOG_INFO, TextFormat("Lava gen : [%d, %d]", crack.back().pos.x, crack.back().pos.y));      

            next_lava.x = temp.pos.x + on_y*dir;
            next_lava.y = temp.pos.y + on_x*dir;
            lava_ani_cd = 0;

        }
    }
    else if(lava_gen)
    {
        lava_ani_cd += GetFrameTime();
        {
            if(lava_ani_cd >= 0.1)
            {
                lava_ani_cd -= 0.1;
                crack_data pusher;
                pusher.pos.x = next_lava.x;
                pusher.pos.y = next_lava.y;
                pusher.timer = 7.5;
                data->map.wall[pusher.pos.x][pusher.pos.y] = true ;
                data->map.ocupy[pusher.pos.x][pusher.pos.y] = true ;
                crack.push_back(pusher);
                TraceLog(LOG_INFO, TextFormat("Lava gen : [%d, %d]", crack.back().pos.x, crack.back().pos.y));

                next_lava.x += on_y*dir;
                next_lava.y += on_x*dir;
                if(next_lava.x < 0 || next_lava.x > 19 || next_lava.y < 0 || next_lava.y > 19)
                {
                    lava_gen = false;
                }
            }
        }
    }
    else
    {
        lava_cd += GetFrameTime();
        if(lava_cd >= 2.5)
        {
            lava_cd = 0;
            LavaGen();
        }
    }
    
    //crack update
    for(crack_data& c : crack)
    {
        c.timer -= GetFrameTime();
    }

    while(!crack.empty() && crack.front().timer <= 0)
    {
        data->map.wall[crack.front().pos.x][crack.front().pos.y] = false ;
        data->map.ocupy[crack.front().pos.x][crack.front().pos.y] = false ;
        crack.erase(crack.begin());
    }

}

int Pele::Update()
{

    if(pass_count== pass)
    {
        //win=true;
        //DialogueShow(data, lines[GetRandomValue(5, 7)], 3);
        return 1;
    }
    if(fail)
    {
        TraceLog(LOG_INFO, "failed");
        //DialogueShow(data, lines[GetRandomValue(8, 10)], 2);
        return -1;
    }
    LavaUpdate();
    return 0;
}

void Pele::Draw(Data* data)
{
    Texture2D sprite;
    sprite = data->rsc.lachesis;
    DrawTexture(sprite, 748, 20, WHITE);
    if(warning)
    {
        int px = on_x ? gen_row : ((dir == 1) ? -1 : 20);
        int py = on_y ? gen_row : ((dir == 1) ? -1 : 20);
        DrawTexture(data->rsc.fog, 
                    data->map.map_x + GRID*px,
                    data->map.map_y + GRID*py,
                    WHITE); 
    }
    for(crack_data& c :crack)
    {
        int px = c.pos.x, py = c.pos.y;
        DrawTexture(data->rsc.lachesis_select, 
                    data->map.map_x + GRID*px,
                    data->map.map_y + GRID*py,
                    WHITE);
    }
}

void Pele::PreDraw(Data* data)
{
    return;
}
