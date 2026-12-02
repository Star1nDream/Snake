#include "menu.h"
#include "color.h"

static int w=20;
static int h=20;

void MapInnit()
{
    w = GetArenaWidth();
    h = GetArenaHeight();
}

void MapDraw()
{
    for(int i=1;i<w;i++)
    {
        DrawRectangle(480-GRID*(w-2*i)/2-1, 270-GRID*h/2, 2, GRID*h, Grey[1]);
    }
    for(int i=1;i<h;i++)
    {
        DrawRectangle(480-GRID*w/2, 270-GRID*(h-2*i)/2-1, GRID*w, 2, Grey[1]);
    }
    //outer grid
    DrawRectangle(480-GRID*w/2-2, 270-GRID*h/2, 4, GRID*h, Grey[2]);
    DrawRectangle(480+GRID*w/2-2, 270-GRID*h/2, 4, GRID*h, Grey[2]);
    DrawRectangle(480-GRID*w/2-2, 270-GRID*h/2-2, GRID*w+4, 4, Grey[2]);
    DrawRectangle(480-GRID*w/2-2, 270+GRID*h/2-2, GRID*w+4, 4, Grey[2]);
}