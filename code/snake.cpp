#include "snake.h"
#include "menu.h"
#include "map.h"
#include "data.h"
#include "RSCManager.h"
#include "color.h"
#include "apple.h"
#include "booster.h"
#include "shield.h"
#include "sub.h"

using namespace std;

static Point StepPoint(Point p, Direction d)
{
    switch (d)
    {
        case UP:    p.y--; break;
        case DOWN:  p.y++; break;
        case LEFT:  p.x--; break;
        case RIGHT: p.x++; break;
    }
    return p;
}

static bool IsInsideMap(const MapData& map, Point p)
{
    return p.x >= 0 && p.x < map.w && p.y >= 0 && p.y < map.h;
}

static bool IsBodyAt(const SnakeData& snake, Point p)
{
    for (size_t i = 0; i < snake.snake.size() - 1; i++)
    {
        if (snake.snake[i].x == p.x && snake.snake[i].y == p.y)
            return true;
    }
    return false;
}

// 嘗試抵擋致命碰撞：無敵中直接通過；有盾牌則扣 1 並啟動無敵；否則回傳 false
static bool TryUseShield(SnakeData* snake)
{
    if (snake->invincibleTimer > 0.0f)
    {
        return true;
    }
    if (snake->shieldCount > 0)     
    {
        snake->shieldCount--;
        snake->invincibleTimer = snake->invincibleDuration;
        return true;
    }
    return false;
}

// 撞到邊界時，從兩個垂直方向中挑一個不會出界的方向（優先挑沒障礙也沒蛇身的）
static Direction PickBounceDirection(Data* data)
{
    Direction candidates[2];
    if (data->snake.dir == UP || data->snake.dir == DOWN)
    {
        candidates[0] = RIGHT;
        candidates[1] = LEFT;
    }
    else
    {
        candidates[0] = DOWN;
        candidates[1] = UP;
    }

    Point head = data->snake.snake[0];

    // 優先選「界內、無障礙、無蛇身」的方向
    for (Direction d : candidates)
    {
        Point p = StepPoint(head, d);
        if (IsInsideMap(data->map, p) &&
            !data->map.wall[p.x][p.y] &&
            !IsBodyAt(data->snake, p))
        {
            return d;
        }
    }

    // 兩個垂直方向都有障礙或蛇身時，只要選「在界內」即可（此時已進入無敵可直接穿過）
    for (Direction d : candidates)
    {
        Point p = StepPoint(head, d);
        if (IsInsideMap(data->map, p))
        {
            return d;
        }
    }

    return data->snake.dir;
}

// 初始化蛇的位置（mapSize 請傳入格子數：10、15 或 20）
void SnakeSetup(Data* data)
{
    data->snake.gameOver = false;
    data->snake.dir = UP;
    data->snake.nextDir = UP;
    data->snake.moveTimer = 0.0f;
    data->snake.DeathTimer = 0.0;
    data->snake.MOVE_INTERVAL=0.15f;
    data->snake.shieldCount = 0;
    data->snake.invincibleTimer = 0.0f;
    data->snake.invincibleDuration = 3.0f; // example invincible duration after using shield
    data->snake.boostTimer = 0.0f;
    data->snake.boostDuration = 5.0f; // example duration for speed boost
    data->snake.boostFactor = 0.55f;   // example speed boost factor (lower is faster)
    data->snake.snake.clear();

    // 在地圖中央初始化 3 節身體（頭朝上、身體往下）
    int startX = data->map.w / 2;
    int startY = data->map.h/ 2+1;
    for (int i = 0; i < 3; i++)
    {
        data->snake.snake.push_back({startX, startY-(i==0)});
    }
}

// 讀取鍵盤輸入（支援 WASD 與方向鍵）
void SnakeInput(SnakeData* snake)
{
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && snake->dir != DOWN)
        snake->nextDir = UP;
    else if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && snake->dir != UP)
        snake->nextDir = DOWN;
    else if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) && snake->dir != RIGHT)
        snake->nextDir = LEFT;
    else if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && snake->dir != LEFT)
        snake->nextDir = RIGHT;
}

// 更新蛇的移動與碰撞邏輯
void SnakeLogic(Data* data)
{
    if (data->snake.gameOver || data->snake.snake.empty()) 
    {
        return; // game over'd
    }
    float currentInterval = data->snake.MOVE_INTERVAL;
    if (data->snake.boostTimer > 0.0f)
    {
        currentInterval *= data->snake.boostFactor; // apply speed boost
    }

    data->snake.moveTimer += GetFrameTime();
    if (data->snake.moveTimer < currentInterval) return;
    data->snake.moveTimer -= currentInterval;

    data->snake.dir = data->snake.nextDir;

    // 1. 計算下一步蛇頭的格子座標
    Point nextHead = StepPoint(data->snake.snake[0], data->snake.dir);

    // 2. 撞到四個邊界判定：有盾牌或無敵時自動轉向並繼續
    if (!IsInsideMap(data->map, nextHead))
    {
        if (TryUseShield(&data->snake))
        {
            Direction bounceDir = PickBounceDirection(data);
            data->snake.dir = bounceDir;
            data->snake.nextDir = bounceDir; // 同步更新，避免下一格又撞回牆邊
            nextHead = StepPoint(data->snake.snake[0], data->snake.dir);
        }
        else
        {
            data->dialog.displayTimer = 0;
            data->snake.gameOver = true;
            return;
        }
    }

    // 3. 撞到障礙物 (wall) 判定：有盾牌或無敵時直接穿過
    if (data->map.wall[nextHead.x][nextHead.y])
    {
        if (!TryUseShield(&data->snake))
        {
            data->snake.gameOver = true;
            return;
        }
    }

    // 4. 撞到自己身體判定：有盾牌或無敵時直接穿過
    if (IsBodyAt(data->snake, nextHead))
    {
        if (!TryUseShield(&data->snake))
        {
            data->dialog.displayTimer = 0;
            data->snake.gameOver = true;
            return;
        }
    }

    // 5. 頭增尾刪：吃到蘋果就不刪尾巴
    data->snake.snake.insert(data->snake.snake.begin(), nextHead);
    if (AppleCheckEat(data, nextHead))
    {
        AppleSpawn(data);
    }
    else
    {
        data->snake.snake.pop_back();
    }

    // 6. 吃到Booster觸發/刷新加速
    if (BoosterCheckEat(data, nextHead))
    {
        data->booster.active = false;
        data->snake.boostTimer = data->snake.boostDuration; // reset boost timer
    }

    // 7. 吃到盾牌:盾牌數+1
    if (ShieldCheckEat(data, nextHead))
    {
        data->shield.active = false;
        data->snake.shieldCount++;
    }

    // 8. 吃到 sub 道具：縮短蛇身（保底 3 節）
    if (SubCheckEat(data, nextHead))
    {
        data->sub.active = false;
        SubApplyEffect(data);
    }
    //BossCollision();
}

bool GetGameOver(SnakeData* snake)
{
    return snake->gameOver;
}

// 繪製蛇身

Texture2D SnakeTextureDecide(int t, Data* data)
{
    if(t==0)
    {
        return data->rsc.snake_head;
    }    
    else if(t==data->snake.snake.size()-1)
    {
        return data->rsc.snake_tail;
    }
    Point v,u;
    v.x=data->snake.snake[t-1].x-data->snake.snake[t].x;
    v.y=data->snake.snake[t-1].y-data->snake.snake[t].y;
    u.x=data->snake.snake[t].x-data->snake.snake[t+1].x;
    u.y=data->snake.snake[t].y-data->snake.snake[t+1].y;
    int cross = v.x*u.y - u.x*v.y;
    if(cross > 0)
    {
        return data->rsc.snake_turn_left;
    }
    else if(cross <0)
    {
        return data->rsc.snake_turn_right;
    }
    else
    {
        return data->rsc.snake_body;
    }
}

float SnakeTurnDecide(int t, SnakeData* snake)
{
    if(t==0)
    {
        if(snake->dir == UP)
        {
            return 0;
        }
        else if(snake->dir == RIGHT)
        {
            return 90;
        }
        else if(snake->dir == DOWN)
        {
            return 180;
        }
        else if(snake->dir == LEFT)
        {
            return 270;
        }
    }
    else if(t==snake->snake.size()-1)
    {
        Point u;
        u.x=snake->snake[t-1].x-snake->snake[t].x;
        u.y=snake->snake[t-1].y-snake->snake[t].y;
        if(u.y<0)
        {
            return 0;
        }
        else if(u.x>0)
        {
            return 90;
        }
        else if(u.y>0)
        {
            return 180;
        }
        else if(u.x<0)
        {
            return 270;
        }
    }
    else
    {
        Point v;
        v.x=snake->snake[t-1].x-snake->snake[t+1].x;
        v.y=snake->snake[t-1].y-snake->snake[t+1].y;
        if(v.x==0 || v.y==0)
        {
            if(v.y<0)
            {
                return 0;
            }
            else if(v.y>0)
            {
                return 180;
            }
            else if(v.x>0)
            {
                return 90;
            }
            else if(v.x<0)
            {
                return 270;
            }
        }
        else
        {
            if(v.y<0)
            {
                if(v.x>0)
                {
                    return 0;
                }
                else
                {
                    return 270;
                }
            }
            else if(v.y>0)
            {
                if(v.x>0)
                {
                    return 90;
                }
                else
                {
                    return 180;
                }
            }
        }
    }
    return 0;
}

void SnakeDraw(Data* data)
{
    Color tint = WHITE;
    if (data->snake.invincibleTimer > 0.0f)
    {
        bool blink = ((int)(data->snake.invincibleTimer * 12.0f) % 2) == 0;
        tint = blink ? Blue[2] : WHITE;
    }
    else if (data->snake.boostTimer > 0.0f) tint = Yellow[2];
    else if (data->snake.shieldCount > 0) tint = Green[2];
    float px, py;
    for (int i = data->snake.snake.size()-1; i >=0 ; i--)
    {
        px = data->map.map_x + data->snake.snake[i].x * GRID;
        py = data->map.map_y + data->snake.snake[i].y * GRID;
        //DrawRectangle(px+1, py+1 ,GRID-2, GRID-2, Yellow[0]);
        DrawTexturePro(SnakeTextureDecide((int)i, data),
                    {0, 0, GRID, GRID},
                    {px+GRID/2, py+GRID/2, GRID, GRID},
                    {GRID/2, GRID/2},
                SnakeTurnDecide((int)i, &data->snake),
                WHITE);
    }
}

bool SnakeDTimeUpdate(SnakeData* snake)
{
    if(snake->gameOver)
    {
        snake->DeathTimer += GetFrameTime();
    }
    return snake->DeathTimer >= DeathAniTime;
}