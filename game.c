#include "raylib.h"
#include <stdio.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define GRID_SIZE 10
#define BORDER_SIZE 1
#define GRID_WIDTH 80
#define GRID_HEIGHT 60

static void InitGame(void);
static void UpdateGame(void);
static void DrawGame(void);
static void UnloadGame(void);
static void UpdateDrawFrame(void);

typedef struct
{
    bool isAlive;
} Cell;

typedef struct GameModel
{
    Cell grid[GRID_WIDTH][GRID_HEIGHT];
} GameModel;

static GameModel gameModel;

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Conway's Game of Life");
    InitGame();
#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }
#endif

    // UnloadGame();
    // CloseWindow();
    return 0;
}

static void InitGame(void)
{
    for (int i = 0; i < GRID_WIDTH; i++)
    {
        for (int j = 0; j < GRID_HEIGHT; j++)
        {
            gameModel.grid[i][j] = (Cell) { false };
        }
    }

    gameModel.grid[20][20] = (Cell) { true };
}

static void DrawGame(void)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    for (int i = 0; i < GRID_WIDTH; i++)
    {
        for (int j = 0; j < GRID_HEIGHT; j++)
        {
            Color color = BLACK;
            if (gameModel.grid[i][j].isAlive)
            {
                color = GREEN;
            }
            DrawRectangle((i * GRID_SIZE) + BORDER_SIZE, (j * GRID_SIZE) + BORDER_SIZE, GRID_SIZE - (2 * BORDER_SIZE), GRID_SIZE - (2 * BORDER_SIZE), color);
        }
    }
    EndDrawing();
}

static void UpdateGame(void)
{}

static void UpdateDrawFrame(void)
{
    UpdateGame();
    DrawGame();
}
