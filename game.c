#include "raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

static void InitGame(void);
static void UpdateGame(void);
static void DrawGame(void);
static void UnloadGame(void);
static void UpdateDrawFrame(void);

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
{}

static void DrawGame(void)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    EndDrawing();
}

static void UpdateGame(void)
{}

static void UpdateDrawFrame(void)
{
    UpdateGame();
    DrawGame();
}
