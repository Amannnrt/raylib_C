#include <raylib.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 20
#define GRID_W 40
#define GRID_H 30
#define MAX_LEN 1000

typedef struct {
    int x;
    int y;
} Pos;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

int main() {
    InitWindow(800, 600, "Snake");
    SetTargetFPS(60);
    srand(time(NULL));
    Pos snake[MAX_LEN];
    int length = 1;

    snake[0] = (Pos){20, 15};

    Direction dir = RIGHT;

    Pos food = {
        rand() % GRID_W,
        rand() % GRID_H
    };

    float timer = 0;
    float moveDelay = 0.15f;
    bool gameOver = false;
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_W) && dir != DOWN)
            dir = UP;
        if (IsKeyPressed(KEY_S) && dir != UP)
            dir = DOWN;
        if (IsKeyPressed(KEY_A) && dir != RIGHT)
            dir = LEFT;
        if (IsKeyPressed(KEY_D) && dir != LEFT)
            dir = RIGHT;
        if (!gameOver) {
            timer += GetFrameTime();
            if (timer >= moveDelay) {
                timer = 0;
                Pos newHead = snake[0];
                switch (dir) {
                    case UP:    newHead.y--; break;
                    case DOWN:  newHead.y++; break;
                    case LEFT:  newHead.x--; break;
                    case RIGHT: newHead.x++; break;
                }

                // wall collision
                if (newHead.x < 0 || newHead.x >= GRID_W ||
                    newHead.y < 0 || newHead.y >= GRID_H) {
                    gameOver = true;
                }

                // self collision
                for (int i = 0; i < length; i++) {
                    if (snake[i].x == newHead.x &&
                        snake[i].y == newHead.y) {
                        gameOver = true;
                    }
                }
                if (!gameOver) {

                    bool ateFood =(newHead.x == food.x &&newHead.y == food.y);
                    // shift body
                    for (int i = length; i > 0; i--) {
                        snake[i] = snake[i - 1];
                    }
                    snake[0] = newHead;
                    if (ateFood) {
                        length++;

                        food.x = rand() % GRID_W;
                        food.y = rand() % GRID_H;
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (gameOver) {
            DrawText("GAME OVER", 250, 250, 40, RED);
        } else {

            // snake
            for (int i = 0; i < length; i++) {
                DrawRectangle(snake[i].x * CELL_SIZE,snake[i].y * CELL_SIZE,CELL_SIZE,CELL_SIZE,i == 0 ? DARKGREEN : GREEN);
            }
            DrawRectangle(food.x * CELL_SIZE,food.y * CELL_SIZE,CELL_SIZE,CELL_SIZE,RED);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
