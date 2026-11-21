#include "include/raylib.h"

int main(void)
{

const int screenWidth = 800;
const int screenHeight = 600;
int  velocity = 0;
bool pause = false;

InitWindow(screenWidth, screenHeight, "fighting game");

SetTargetFPS(60);


Rectangle player = {
        .x = (screenWidth / 2),
        .y =  590,
        .width = 50,
        .height = 15
    };

// Main game loop
while (!WindowShouldClose())
{
    float dt = GetFrameTime();
            
    // Update
        if (IsKeyDown(KEY_A)) velocity -= 5 ;
        if (IsKeyDown(KEY_D)) velocity += 5 ;

        player.x += velocity * dt;

        if (player.x + player.width >= screenWidth){
            velocity = 0;
            player.x = screenWidth - player.width;
        }

        if (player.x <= 0){
            velocity = 0;
            player.x = 0;
        }



    // Draw
    BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawRectangle(player.x, player.y, player.width, player.height, RED);

    EndDrawing();
}

    CloseWindow();        

    return 0;
}

