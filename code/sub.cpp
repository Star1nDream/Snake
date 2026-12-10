#include "sub.h"
#include "data.h"
#include <vector>

static bool IsSubTileBlocked(Data* data, int x, int y)
{
    // 1. 檢查障礙物（若你的 map.h 仍使用 ocupy，請將 wall 改回 ocupy）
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

    // 3. 檢查其他道具，避免重疊
    if (data->apple.active && data->apple.pos.x == x && data->apple.pos.y == y)
    {
        return true;
    }
    if (data->booster.active && data->booster.pos.x == x && data->booster.pos.y == y)
    {
        return true;
    }
    if (data->shield.active && data->shield.pos.x == x && data->shield.pos.y == y)
    {
        return true;
    }

    return false;
}

void SubReset(Data* data)
{
    data->sub.active = false;
    data->sub.spawnTimer = 0.0f;
    data->sub.lifeTimer = 0.0f;
}

void SubSpawn(Data* data)
{
    std::vector<Point> emptyTiles;
    emptyTiles.reserve(data->map.w * data->map.h);

    for (int y = 0; y < data->map.h; y++)
    {
        for (int x = 0; x < data->map.w; x++)
        {
            if (!IsSubTileBlocked(data, x, y))
            {
                emptyTiles.push_back({ x, y });
            }
        }
    }

    if (emptyTiles.empty())
    {
        data->sub.active = false;
        return;
    }

    int idx = GetRandomValue(0, (int)emptyTiles.size() - 1);
    data->sub.pos = emptyTiles[idx];
    data->sub.active = true;
    data->sub.lifeTimer = data->sub.lifeDuration;
}

void SubUpdate(Data* data)
{
    float dt = GetFrameTime();

    if (!data->sub.active)
    {
        data->sub.spawnTimer += dt;
        if (data->sub.spawnTimer >= data->sub.spawnInterval)
        {
            data->sub.spawnTimer = 0.0f;
            SubSpawn(data);
        }
    }
    else
    {
        data->sub.lifeTimer -= dt;
        if (data->sub.lifeTimer <= 0.0f)
        {
            data->sub.active = false;
        }
    }
}

bool SubCheckEat(Data* data, Point nextHead)
{
    if (!data->sub.active) return false;
    return (nextHead.x == data->sub.pos.x && nextHead.y == data->sub.pos.y);
}

void SubApplyEffect(Data* data)
{
    for (int i = 0; i < data->sub.shrinkAmount; i++)
    {
        if ((int)data->snake.snake.size() > data->sub.minLength)
        {
            data->snake.snake.pop_back();
        }
    }
}
 
void SubDraw(Data* data)
{
    if (!data->sub.active) return;

    // 最後 2 秒閃爍提示即將消失
    bool visible = (data->sub.lifeTimer > 2.0f) ||
                   (((int)(data->sub.lifeTimer * 8.0f) % 2) == 0);
    if (!visible) return;

    float px = data->map.map_x + data->sub.pos.x * GRID;
    float py = data->map.map_y + data->sub.pos.y * GRID;

    DrawTexturePro(
        data->rsc.sub,
        { 0, 0, (float)data->rsc.sub.width, (float)data->rsc.sub.height },
        { px, py, (float)GRID, (float)GRID },
        { 0, 0 },
        0.0f,
        WHITE
    );
}