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
    spawntime = 0.9;
    decaytime = 5;
    fail=false;
    for(int i=0; i<20; i++)
    {
        lava_row[0][i]= false;
        lava_row[1][i]= false;
    }
    preTimer = 1;
    warning = false;
    lava_gen = false;

    icey = false ;
    //ice_gen();
    ice_timer = 3;

    core_warning_timer = 2;
    core = false;
    for(int i=8; i <= 11; i++)
    {
        for(int j=8; j<=11; j++)
        {
            data->map.ocupy[i][j] = true;
            //data->map.wall[i][j] = true;
        }
    }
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
    TraceLog(LOG_INFO, TextFormat("Lava Gen Start [%d, %d, %d]", gen_row, on_y, dir));\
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
            temp.timer = decaytime;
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
            if(lava_ani_cd >= 0.07)
            {
                lava_ani_cd -= 0.07;
                if((next_lava.x < 8 || next_lava.x > 11 || next_lava.y < 8 || next_lava.y > 11 || !core)
                    && !(next_lava.x == ice_pos.x && next_lava.y == ice_pos.y))
                {
                    crack_data pusher;
                    pusher.pos.x = next_lava.x;
                    pusher.pos.y = next_lava.y;
                    pusher.timer = decaytime;
                    data->map.wall[pusher.pos.x][pusher.pos.y] = true ;
                    data->map.ocupy[pusher.pos.x][pusher.pos.y] = true ;
                    crack.push_back(pusher);
                    //TraceLog(LOG_INFO, TextFormat("Lava gen : [%d, %d]", crack.back().pos.x, crack.back().pos.y));
                }
                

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
        if(lava_cd >= spawntime)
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

void Pele::ice_gen()
{
    int x,y;
    while(1)
    {
        x = GetRandomValue(2, 17);
        y = GetRandomValue(2, 17);
        if(data->map.ocupy[x][y] == false)
        {
            ice_pos={x, y};
            data->map.ocupy[x][y] == true;
            TraceLog(LOG_INFO, TextFormat("ice gen at [%d, %d]", ice_pos.x, ice_pos.y));
            break;
        }
    }
}

void Pele::ice_update()
{
    if(!icey) // "cool" down
    {
        ice_timer -= GetFrameTime();
        if(ice_timer <= 0)
        {
            ice_gen();
            ice_timer = 3;
            icey = true;
        }
        return ;
    }
    if(ice_pos.x == data->snake.snake[0].x && ice_pos.y == data->snake.snake[0].y) // pushing
    {
        data->map.ocupy[ice_pos.x][ice_pos.y] = false;
        ice_pos.x += (data->snake.snake[0].x - data->snake.snake[1].x);
        ice_pos.y += (data->snake.snake[0].y - data->snake.snake[1].y);

        if(ice_pos.x >= 8 && ice_pos.x <= 11 && ice_pos.y >= 8 && ice_pos.y <= 11) // pushed into the core
        {
            TraceLog(LOG_INFO, "pass");
            pass_count++;
            icey = false;
            return ;
        }
        else if(ice_pos.x < 0 || ice_pos.x > 19 || ice_pos.y < 0 || ice_pos.y > 19 
                || data->map.wall[ice_pos.x][ice_pos.y]) // out of bound or hit wall
        {
            TraceLog(LOG_INFO, "hit wall");
            icey = false;
            return ; 
        }


        data->map.ocupy[ice_pos.x][ice_pos.y] = true;

    }
}



/*void Pele::Collision()
{
    if((ice_pos.x - data->snake.snake[0].x) == (data->snake.snake[0].x - data->snake.snake[1].x) 
        && (ice_pos.y - data->snake.snake[0].y) == (data->snake.snake[0].y - data->snake.snake[1].y))
    {
        data->map.ocupy[ice_pos.x][ice_pos.y] = false;
        ice_pos.x += (ice_pos.x - data->snake.snake[0].x);
        ice_pos.y += (ice_pos.y - data->snake.snake[0].y);
        data->map.ocupy[ice_pos.x][ice_pos.y] = true;
    }
}*/

int Pele::Update()
{

    if(pass_count== pass)
    {
        //win=true;
        //DialogueShow(data, lines[GetRandomValue(5, 7)], 3);

        for(int i=8; i <= 11; i++) // deload core 
        {
            for(int j=8; j<=11; j++)
            {
                data->map.ocupy[i][j] = false;
                data->map.wall[i][j] = false;
            }
        }
        for(crack_data c :crack) // deload lava
        {
            data->map.ocupy[c.pos.x][c.pos.y] = false;
            data->map.wall[c.pos.x][c.pos.y] = false;
        }
        crack.clear();
        return 1;
    }
    if(fail)
    {
        TraceLog(LOG_INFO, "failed");
        //DialogueShow(data, lines[GetRandomValue(8, 10)], 2);
        return -1;
    }
    if(core_warning_timer > 0)
    {
        core_warning_timer -= GetFrameTime();
        if(core_warning_timer <= 0 )
        {
            core = true;
            for(int i=8; i <= 11; i++)
            {
                for(int j=8; j<=11; j++)
                {
                    data->map.wall[i][j] = true;
                    
                }
            }
        }
    }
    LavaUpdate();
    ice_update();
    return 0;
}

void Pele::Draw(Data* data)
{
    Texture2D sprite;
    sprite = data->rsc.lachesis;/////////////to be changed///////
    DrawTexture(sprite, 748, 20, WHITE);
    if(warning)
    {
        int px = on_x ? gen_row : ((dir == 1) ? -1 : 20);
        int py = on_y ? gen_row : ((dir == 1) ? -1 : 20);
        DrawTexture(data->rsc.pele_warn, 
                    data->map.map_x + GRID*px,
                    data->map.map_y + GRID*py,
                    WHITE); 
    }
    for(crack_data& c :crack)
    {
        int px = c.pos.x, py = c.pos.y;
        DrawTexture(data->rsc.pele_lava, 
                    data->map.map_x + GRID*px,
                    data->map.map_y + GRID*py,
                    WHITE);
    }
    if(icey)
    {
        DrawTexture(data->rsc.pele_ice, GridToPix(data, ice_pos.x, 'x'), GridToPix(data, ice_pos.y, 'y'), WHITE);
    }
    DrawTexture(core ? data->rsc.pele_core[pass_count] : data->rsc.pele_core_warn, GridToPix(data, 8, 'x'), GridToPix(data, 8, 'y'), WHITE);
}

void Pele::PreDraw(Data* data)
{
    return;
}
