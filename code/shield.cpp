#include "shield.h"
#include "data.h"
#include "color.h"
#include <vector>

static bool IsShieldTileBlocked(Data* data, int x, int y)
{
    // 1. 檢查障礙物
    if (data->map.ocupy[x][y])
    {
        return true;
    }

    // 2. 檢查蛇身
    for (const Point& seg : data->snake.snake)
    {
        if (seg.x == x && seg.y == y)
        {
            return true;
        }
    }

    // 3. 檢查蘋果，避免道具重疊
    if (data->apple.active && data->apple.pos.x == x && data->apple.pos.y == y)
    {
        return true;
    }

    // 4. 檢查 Booster，避免重疊：
    if (data->booster.active && data->booster.pos.x == x && data->booster.pos.y == y)
    {
        return true;
    }

    // 5. 檢查 Sub，避免重疊：
    if (data->sub.active && data->sub.pos.x == x && data->sub.pos.y == y)
    {
        return true;
    }
    return false;
}

void ShieldReset(Data* data)
{
    data->shield.active = false;
    data->shield.spawnTimer = 0.0f;
    data->shield.lifeTimer = 0.0f;
}

void ShieldSpawn(Data* data)
{
    std::vector<Point> emptyTiles;
    emptyTiles.reserve(data->map.w * data->map.h);

    for (int y = 0; y < data->map.h; y++)
    {
        for (int x = 0; x < data->map.w; x++)
        {
            if (!IsShieldTileBlocked(data, x, y))
            {
                emptyTiles.push_back({ x, y });
            }
        }
    }

    if (emptyTiles.empty())
    {
        data->shield.active = false;
        return;
    }

    int idx = GetRandomValue(0, (int)emptyTiles.size() - 1);
    data->shield.pos = emptyTiles[idx];
    data->shield.active = true;
    data->shield.lifeTimer = data->shield.lifeDuration;
}

void ShieldUpdate(Data* data)
{
    float dt = GetFrameTime();

    // 1. 更新無敵時間倒數
    if (data->snake.invincibleTimer > 0.0f)
    {
        data->snake.invincibleTimer -= dt;
        if (data->snake.invincibleTimer < 0.0f)
        {
            data->snake.invincibleTimer = 0.0f;
        }
    }

    // 2. 更新場上盾牌的生成與過期倒數
    if (!data->shield.active)
    {
        data->shield.spawnTimer += dt;
        if (data->shield.spawnTimer >= data->shield.spawnInterval)
        {
            data->shield.spawnTimer = 0.0f;
            ShieldSpawn(data);
        }
    }
    else
    {
        data->shield.lifeTimer -= dt;
        if (data->shield.lifeTimer <= 0.0f)
        {
            data->shield.active = false;
        }
    }
}

bool ShieldCheckEat(Data* data, Point nextHead)
{
    if (!data->shield.active) return false;
    return (nextHead.x == data->shield.pos.x && nextHead.y == data->shield.pos.y);
}

void ShieldDraw(Data* data)
{
    if (!data->shield.active) return;

    // 最後 2 秒閃爍提示即將消失
    bool visible = (data->shield.lifeTimer > 2.0f) ||
                   (((int)(data->shield.lifeTimer * 8.0f) % 2) == 0);
    if (!visible) return;

    float cx = data->map.map_x + data->shield.pos.x * GRID + GRID / 2.0f;
    float cy = data->map.map_y + data->shield.pos.y * GRID + GRID / 2.0f;

    // 之後若有盾牌貼圖，可比照 AppleDraw 改為 DrawTexturePro
    DrawTexturePro(
    data->rsc.shield,
    { 0, 0, (float)data->rsc.shield.width, (float)data->rsc.shield.height },
    { cx, cy, (float)GRID, (float)GRID },
    { 0, 0 },
    0.0f,
    WHITE
);
}

// 在左側 UI 框內顯示盾牌數量與無敵倒數
void ShieldHUDDraw(Data* data)
{
    DrawTextEx(
        data->rsc.pixeloid,
        TextFormat("SHIELD: %d", data->snake.shieldCount),
        { 32, 80 },
        20,
        1,
        Blue[2]
    );

    if (data->snake.invincibleTimer > 0.0f)
    {
        DrawTextEx(
            data->rsc.pixeloid,
            TextFormat("INVINCIBLE: %.1fs", data->snake.invincibleTimer),
            { 32, 110 },
            16,
            1,
            Grey[6]
        );
    }
}