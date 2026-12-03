#include <vector>

using namespace std;

struct Point {
    int x, y;
};

enum Direction { UP, DOWN, LEFT, RIGHT };

extern bool gameOver;
extern Direction dir;         // 蛇上一次實際移動的方向
extern Direction nextDir;     // 玩家剛按下的新方向（避免單幀內連按兩鍵造成原地 180 度自撞）
extern vector<Point> snake; 

extern float moveTimer;

void SnakeSetup();
void SnakeInput();
void SnakeLogic();
void SnakeDraw();
