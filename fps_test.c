#include "include/raylib.h"


int  main(void)
{

    InitWindow(800, 600, "fps test");
    SetTargetFPS(0);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawFPS(10,10);
        EndDrawing();
    }
    CloseWindow();


    return 0;
}
