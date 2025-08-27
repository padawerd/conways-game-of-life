#include "raylib.h"

#include "consts.h"
#include "structs.h"

#include <stdio.h>
#include <string.h>

static void initGame(void);
static void updateGame(void);
static void drawGame(void);
static void unloadGame(void);
static void updateDrawFrame(void);
static void updateLastUpdateTime(void);
static bool shouldUpdate(void);

static GameModel gameModel;
static float previouslyUpdatedFrameTime;
static float lastUpdateTime; 

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Conway's Game of Life");
    initGame();
#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(updateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        updateDrawFrame();
    }
#endif

    // unloadGame();
    // CloseWindow();
    return 0;
}

static void initGame(void)
{
    updateLastUpdateTime();
    for (int i = 0; i < GRID_WIDTH; i++)
    {
        for (int j = 0; j < GRID_HEIGHT; j++)
        {
            bool isAlive = GetRandomValue(0, 1) == 1;
            gameModel.grid[i][j] = (Cell) { isAlive };
        }
    }
}

static void drawGame(void)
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

static int countAdjacents(int row, int column)
{
    
    Coordinate coordinates[] = { {row - 1, column - 1}, {row, column - 1}, {row + 1, column - 1},
                                 {row - 1, column},                        {row + 1, column},
                                 {row - 1, column + 1}, {row, column + 1}, {row  + 1, column + 1}};

    int adjacents = 0;

    for (int i = 0; i < 8; i++)
    {
        Coordinate current = coordinates[i];
        if (current.row > 0 && current.row < GRID_WIDTH && current.column > 0 && current.column < GRID_HEIGHT) 
        {
            adjacents += gameModel.grid[current.row][current.column].isAlive ? 1 : 0;
        }
    }
    return adjacents;
}

static void updateGame(void)
{
    if (!shouldUpdate())
    {
        return;
    }
    updateLastUpdateTime();
    
    Cell newGrid[GRID_WIDTH][GRID_HEIGHT];
    for (int i = 0; i < GRID_WIDTH; i++)
    {
        for (int j = 0; j < GRID_HEIGHT; j++)
        {
            Cell current = gameModel.grid[i][j];
            int numAdjacents = countAdjacents(i, j);
            if (current.isAlive)
            {
                if (numAdjacents < 2 || numAdjacents > 3)
                {
                    newGrid[i][j] = (Cell) { false };
                } 
                else 
                {
                    newGrid[i][j] = (Cell) { true };
                }
            }
            else 
            {
                if (numAdjacents == 3)
                {
                    newGrid[i][j] = (Cell) { true };
                }
                else 
                {
                    newGrid[i][j] = (Cell) { false };
                }
            }
        }
    }
    memcpy(gameModel.grid, newGrid, sizeof(newGrid));
}

static void updateDrawFrame(void)
{
    updateGame();
    drawGame();
}

static void updateLastUpdateTime(void)
{
    lastUpdateTime = GetTime();
}

static bool shouldUpdate(void)
{
    return GetTime() - lastUpdateTime >= TIMER_LIFE_TIME;
}
