#include "apple.h"
#include "data.h"
#include <vector>

static bool IsTileBlocked(Data* data, int x, int y)
{
    // 1. 檢查障礙物（對齊 map.h 的 bool wall[20][20]）
    if (data->map.wall[x][y])
    {
        return true;
    }

    // 2. 檢查蛇身（含頭與尾）
    for (const Point& seg : data->snake.snake)
    {
        if (seg.x == x && seg.y == y)
        {
            return true;
        }
    }
    // 3. 檢查 Booster，避免道具重疊
    if (data->booster.active && data->booster.pos.x == x && data->booster.pos.y == y)
    {
        return true;
    }
    // 4. 檢查 Shield，避免道具重疊
    if (data->shield.active && data->shield.pos.x == x && data->shield.pos.y == y)
    {
        return true;
    }
    // 5. 檢查 Sub，避免道具重疊
    if (data->sub.active && data->sub.pos.x == x && data->sub.pos.y == y)
    {
        return true;
    }

    return false;
}

void AppleSpawn(Data* data)
{
    std::vector<Point> emptyTiles;
    emptyTiles.reserve(data->map.w * data->map.h);

    for (int y = 0; y < data->map.h; y++)
    {
        for (int x = 0; x < data->map.w; x++)
        {
            if (!IsTileBlocked(data, x, y))
            {
                emptyTiles.push_back({ x, y });
            }
        }
    }

    // 沒有空格時（滿格通關）避免當機
    if (emptyTiles.empty())
    {
        data->apple.active = false;
        TraceLog(LOG_INFO, "No empty tiles left for apple!");
        return;
    }

    int idx = GetRandomValue(0, (int)emptyTiles.size() - 1);
    data->apple.pos = emptyTiles[idx];
    data->apple.active = true;
}

bool AppleCheckEat(Data* data, Point nextHead)
{
    if (!data->apple.active) return false;
    return (nextHead.x == data->apple.pos.x && nextHead.y == data->apple.pos.y);
}

void AppleDraw(Data* data)
{
    if (!data->apple.active) return;

    float px = data->map.map_x + data->apple.pos.x * GRID;
    float py = data->map.map_y + data->apple.pos.y * GRID;

    DrawTexturePro(
        data->rsc.apple,
        { 0, 0, (float)data->rsc.apple.width, (float)data->rsc.apple.height },
        { px, py, (float)GRID, (float)GRID },
        { 0, 0 },
        0.0f,
        WHITE
    );
}