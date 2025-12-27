#include "raylib.h"
#include "Juego.h"

int main()
{
    InitWindow(1200, 900, "MAVI UNIDAD 6 - ENZO SERAFINI");
    SetTargetFPS(60);

    Juego juego;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        juego.Update(dt);
        juego.Draw();
    }

    CloseWindow();
    return 0;
}
