#include <iostream>
#include <vector>
#include <conio.h>   // 提供 _kbhit() 與 _getch() 讀取鍵盤
#include <windows.h> // 提供 Sleep() 與游標控制

using namespace std;

// 遊戲地圖尺寸（含外圍牆壁）
const int WIDTH = 30;
const int HEIGHT = 15;

// 座標結構
struct Point {
    int x, y;
};

// 移動方向
enum Direction { UP, DOWN, LEFT, RIGHT };

bool gameOver;
Direction dir;
vector<Point> snake; // snake[0] 為蛇頭

// 隱藏閃爍的終端機游標
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

// 將游標移回左上角 (0, 0)，避免使用 system("cls") 造成畫面嚴重閃爍
void resetCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(consoleHandle, cursorPosition);
}

// 初始化遊戲狀態
void Setup() {
    gameOver = false;
    dir = UP; // 預設向上移動
    snake.clear();

    // 初始化 5 節身體，方便測試轉彎撞到自己
    int startX = WIDTH / 2;
    int startY = HEIGHT / 2;
    for (int i = 0; i < 5; i++) {
        snake.push_back({startX, startY + i});
    }
}

// 繪製地圖與蛇
void Draw() {
    resetCursor();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // 1. 繪製上下左右邊界牆壁
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                cout << "#";
            }
            // 2. 繪製蛇頭與蛇身
            else {
                bool isSnakePart = false;
                for (size_t i = 0; i < snake.size(); i++) {
                    if (snake[i].x == x && snake[i].y == y) {
                        cout << (i == 0 ? "O" : "o"); // O 為蛇頭，o 為身體
                        isSnakePart = true;
                        break;
                    }
                }
                if (!isSnakePart) {
                    cout << " ";
                }
            }
        }
        cout << "\n";
    }
    cout << "控制方式: W(上) S(下) A(左) D(右) | 按 X 結束\n";
}

// 讀取鍵盤輸入
void Input() {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'w': case 'W':
                if (dir != DOWN) dir = UP; // 防止直接 180 度反向撞死自己
                break;
            case 's': case 'S':
                if (dir != UP) dir = DOWN;
                break;
            case 'a': case 'A':
                if (dir != RIGHT) dir = LEFT;
                break;
            case 'd': case 'D':
                if (dir != LEFT) dir = RIGHT;
                break;
            case 'x': case 'X':
                gameOver = true;
                break;
        }
    }
}

// 更新移動與碰撞邏輯
void Logic() {
    // 1. 計算下一步蛇頭的新座標
    Point nextHead = snake[0];
    switch (dir) {
        case UP:    nextHead.y--; break;
        case DOWN:  nextHead.y++; break;
        case LEFT:  nextHead.x--; break;
        case RIGHT: nextHead.x++; break;
    }

    // 2. 判定是否撞到牆壁
    if (nextHead.x <= 0 || nextHead.x >= WIDTH - 1 ||
        nextHead.y <= 0 || nextHead.y >= HEIGHT - 1) {
        gameOver = true;
        return;
    }

    // 3. 判定是否撞到自己（檢查到 size() - 1，因為最後一節尾巴會同時移開）
    for (size_t i = 0; i < snake.size() - 1; i++) {
        if (snake[i].x == nextHead.x && snake[i].y == nextHead.y) {
            gameOver = true;
            return;
        }
    }

    // 4. 執行移動：插入新蛇頭，並移除舊蛇尾
    snake.insert(snake.begin(), nextHead);
    snake.pop_back();
}

int main() {
    hideCursor();
    Setup();

    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(150); // 控制移動速度（毫秒），數字越小越快
    }

    cout << "\n遊戲結束 (Game Over)！你撞到牆壁或自己了。\n";
    return 0;
}