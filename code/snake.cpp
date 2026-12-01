#include <iostream>  // 提供標準輸入輸出功能 (cout)
#include <vector>    // 提供動態陣列 (vector) 來儲存蛇身每一節的座標
#include <cstdlib>   // 提供 system("cls") 清除畫面指令
#include <conio.h>   // 提供 _kbhit() 與 _getch()，實現免按 Enter 即時讀取鍵盤
#include <windows.h> // 提供 Sleep() 延遲與 Windows 終端機游標控制功能

using namespace std;

// 遊戲地圖的寬度與高度（包含最外圍的 # 牆壁）
const int WIDTH = 30;
const int HEIGHT = 15;

// 定義二維座標結構，用來表示蛇身各節的位置
struct Point {
    int x, y;
};

// 定義蛇的移動方向
enum Direction { UP, DOWN, LEFT, RIGHT };

// 全域變數：遊戲狀態
bool gameOver;       // 遊戲是否結束（撞牆、撞到自己或按 X 鍵時為 true）
Direction dir;       // 目前蛇頭的移動方向
vector<Point> snake; // 儲存整條蛇的座標，snake[0] 代表蛇頭，其餘為蛇身

// 隱藏終端機閃爍的白色游標，讓遊戲畫面更乾淨
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE; // 設為 FALSE 隱藏游標
    SetConsoleCursorInfo(consoleHandle, &info);
}

// 將游標重設回終端機左上角 (0, 0)
// 每次重繪畫面時直接從左上角覆蓋輸出，避免反覆使用 system("cls") 導致畫面嚴重閃爍
void resetCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(consoleHandle, cursorPosition);
}

// 初始化遊戲參數與蛇的初始位置
void Setup() {
    gameOver = false;
    dir = UP;       // 開局預設向上移動
    snake.clear();  // 清空蛇身資料（方便未來重新開始遊戲）

    // 設定蛇頭初始位置在地圖正中央，並往下延伸產生 5 節初始長度（方便測試自撞）
    int startX = WIDTH / 2;
    int startY = HEIGHT / 2;
    for (int i = 0; i < 5; i++) {
        snake.push_back({startX, startY + i});
    }
}

// 繪製整個遊戲畫面（牆壁、蛇、操作提示）
void Draw() {
    resetCursor(); // 游標歸零，準備從頭覆寫畫面

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // 1. 判斷是否為上下左右四條邊界牆壁
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                cout << "#";
            } else {
                // 2. 檢查目前 (x, y) 座標是否為蛇身的一部分
                bool isSnakePart = false;
                for (size_t i = 0; i < snake.size(); i++) {
                    if (snake[i].x == x && snake[i].y == y) {
                        cout << (i == 0 ? "O" : "o"); // 索引 0 為蛇頭 'O'，其餘身體為 'o'
                        isSnakePart = true;
                        break;
                    }
                }
                // 3. 既不是牆壁也不是蛇，則印出空白字元
                if (!isSnakePart) {
                    cout << " ";
                }
            }
        }
        cout << "\n"; // 畫完一列後換行
    }
    // 顯示操作說明（保持純英文以避免終端機編碼亂碼）
    cout << "Controls: W(Up) S(Down) A(Left) D(Right) | X to Quit\n";
}

// 偵測並處理玩家的鍵盤輸入
void Input() {
    if (_kbhit()) { // 檢查鍵盤緩衝區是否有按鍵被按下（不會卡住程式等待輸入）
        char key = _getch(); // 直接讀取按下的字元
        switch (key) {
            case 'w': case 'W':
                if (dir != DOWN) dir = UP;    // 往上：防止正在往下時直接 180 度反向撞死自己
                break;
            case 's': case 'S':
                if (dir != UP) dir = DOWN;    // 往下
                break;
            case 'a': case 'A':
                if (dir != RIGHT) dir = LEFT; // 往左
                break;
            case 'd': case 'D':
                if (dir != LEFT) dir = RIGHT; // 往右
                break;
            case 'x': case 'X':
                gameOver = true;              // 按 X 鍵手動結束遊戲
                break;
        }
    }
}

// 更新遊戲邏輯：計算下一步位置與碰撞判定
void Logic() {
    // 1. 複製目前蛇頭座標，並根據當前方向計算下一步的新蛇頭位置
    Point nextHead = snake[0];
    switch (dir) {
        case UP:    nextHead.y--; break; // Y 軸往上為減
        case DOWN:  nextHead.y++; break; // Y 軸往下為加
        case LEFT:  nextHead.x--; break; // X 軸往左為減
        case RIGHT: nextHead.x++; break; // X 軸往右為加
    }

    // 2. 撞牆判定：檢查新蛇頭是否碰觸到上下左右邊界牆壁
    if (nextHead.x <= 0 || nextHead.x >= WIDTH - 1 ||
        nextHead.y <= 0 || nextHead.y >= HEIGHT - 1) {
        gameOver = true;
        return;
    }

    // 3. 自撞判定：檢查新蛇頭是否撞到自己的身體
    // 只檢查到 size() - 1，因為移動時最後一節尾巴會同時往前移開，不會撞到
    for (size_t i = 0; i < snake.size() - 1; i++) {
        if (snake[i].x == nextHead.x && snake[i].y == nextHead.y) {
            gameOver = true;
            return;
        }
    }

    // 4. 執行移動（頭增尾刪）：在陣列最前端插入新蛇頭，並刪除最後一節舊蛇尾
    snake.insert(snake.begin(), nextHead);
    snake.pop_back();
}

int main() {
    system("cls"); // 遊戲啟動前先清空終端機原有的指令文字，避免畫面重疊
    hideCursor();  // 隱藏游標
    Setup();       // 初始化遊戲

    // 遊戲主迴圈：只要沒結束就持續執行「繪製 -> 讀取輸入 -> 更新邏輯 -> 延遲」
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(150); // 暫停 150 毫秒，控制蛇的移動速度（數值越小移動越快）
    }

    // 跳出迴圈代表遊戲結束，印出結束訊息
    cout << "\nGame Over! You hit a wall or yourself.\n";
    return 0;
}