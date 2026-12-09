#include "booster.h"
#include "data.h"
#include "color.h"
#include <vector>

static bool IsBoosterTileBlocked(Data* data, int x, int y)
{
    // 1. 檢查障礙物
    if (data->map.wall[x][y])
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
    // 4. 檢查 Shield，避免道具重疊
    if (data->shield.active && data->shield.pos.x == x && data->shield.pos.y == y)
    {
        return true;
    }
    // // 5. 檢查 sub，避免道具重疊
    // if (data->sub.active && data->sub.pos.x == x && data->sub.pos.y == y)
    // {
    //     return true;
    // }
    return false;
}

void BoosterReset(Data* data)
{
    data->booster.active = false;
    data->booster.spawnTimer = 0.0f;
    data->booster.lifeTimer = 0.0f;
}

void BoosterSpawn(Data* data)
{
    std::vector<Point> emptyTiles;
    emptyTiles.reserve(data->map.w * data->map.h);

    for (int y = 0; y < data->map.h; y++)
    {
        for (int x = 0; x < data->map.w; x++)
        {
            if (!IsBoosterTileBlocked(data, x, y))
            {
                emptyTiles.push_back({ x, y });
            }
        }
    }

    if (emptyTiles.empty())
    {
        data->booster.active = false;
        return;
    }

    int idx = GetRandomValue(0, (int)emptyTiles.size() - 1);
    data->booster.pos = emptyTiles[idx];
    data->booster.active = true;
    data->booster.lifeTimer = data->booster.lifeDuration;
}

void BoosterUpdate(Data* data)
{
    float dt = GetFrameTime();

    // 1. 更新蛇身上的加速倒數
    if (data->snake.boostTimer > 0.0f)
    {
        data->snake.boostTimer -= dt;
        if (data->snake.boostTimer < 0.0f)
        {
            data->snake.boostTimer = 0.0f;
        }
    }

    // 2. 更新場上 Booster 的生成與存在倒數
    if (!data->booster.active)
    {
        data->booster.spawnTimer += dt;
        if (data->booster.spawnTimer >= data->booster.spawnInterval)
        {
            data->booster.spawnTimer = 0.0f;
            BoosterSpawn(data);
        }
    }
    else
    {
        data->booster.lifeTimer -= dt;
        if (data->booster.lifeTimer <= 0.0f)
        {
            data->booster.active = false;
        }
    }
}

bool BoosterCheckEat(Data* data, Point nextHead)
{
    if (!data->booster.active) return false;
    return (nextHead.x == data->booster.pos.x && nextHead.y == data->booster.pos.y);
}

void BoosterDraw(Data* data)
{
    if (!data->booster.active) return;

    // 最後 2 秒閃爍提醒
    bool visible = (data->booster.lifeTimer > 2.0f) ||
                   (((int)(data->booster.lifeTimer * 8.0f) % 2) == 0);
    if (!visible) return;

    float px = data->map.map_x + data->booster.pos.x * GRID;
    float py = data->map.map_y + data->booster.pos.y * GRID;

    DrawTexturePro(
        data->rsc.fast,
        { 0, 0, (float)data->rsc.fast.width, (float)data->rsc.fast.height },
        { px, py, (float)GRID, (float)GRID },
        { 0, 0 },
        0.0f,
        WHITE
    );
}