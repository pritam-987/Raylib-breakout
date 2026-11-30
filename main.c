#include "include/raylib.h"

typedef struct{
    float radius;
    int x;
    int y;
    Vector2 speed;

}Circle;

typedef struct{
    Rectangle rec;
    bool is_active;
}Bricks;


Bricks brick[10][10] = {0};

void DrawBricks(void);
void InitBricks(void);

int main(void){

    const int screenWidth = 800;
    const int screenHeight = 600;
    const int maxBricks = 100;
    float velocity = 0;
    bool pause = true;
    int score = 0;
    int lives = 3;

    InitWindow(screenWidth, screenHeight, "breakout");

    InitAudioDevice();

    SetTargetFPS(60);

    InitBricks();

    Rectangle player = {
        .x = (screenWidth / 2.0f),
        .y = 590,
        .width = 50,
        .height = 15
        };
    
    Circle circle = {
        .radius = 6,
        .speed = {.x = 200.0f, .y = 200.0f},
        .x = (screenWidth / 2),
        .y = (screenHeight / 2)
    };

    Sound fail = LoadSound("sounds/fail.wav");
    Sound won = LoadSound("sounds/powerup.wav");
    Sound hit = LoadSound("sounds/laser_hit.wav");
    Sound impact = LoadSound("sounds/impact.wav");



    // Main game loop
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        
        if (IsKeyPressed(KEY_P)) pause = !pause;
        else pause; 

        if (!pause){

            if (IsKeyDown(KEY_A)) velocity -= 1500.0f *dt; 
            if (IsKeyDown(KEY_D)) velocity += 1500.0f *dt;

            player.x += velocity * dt;

            if (player.x + player.width >= screenWidth){
                velocity = 0;
                player.x = screenWidth - player.width;
            }

            if (player.x <= 0){
                velocity = 0;
                player.x = 0;
            }

            if ((!IsKeyDown(KEY_A)) && (!IsKeyDown(KEY_D))) {
                velocity *= 0.0;
            }

            circle.x += circle.speed.x *dt ;
            circle.y += circle.speed.y *dt ;

            bool collision1 = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, player);
            if (collision1){
                circle.speed.y *= -1;
                PlaySound(hit);
            }

            for (int i = 0; i < 10; i++){
                for (int j = 0; j<10; j++){
                    if (brick[i][j].is_active){
                        bool collision2 = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, brick[i][j].rec);
                        if (collision2){
                            PlaySound(impact);
                            score += 1;
                            circle.speed.y *= -1;
                            brick[i][j].is_active = false;
                        }
                    }
                }
            }

            if ((circle.x <= circle.radius) || (circle.x >= (screenWidth - circle.radius))){
                circle.speed.x *= -1;
            }

            if (circle.y <= circle.radius){
                circle.y = circle.radius;
                circle.speed.y *= -1;
            }

            if (circle.y + circle.radius >= screenHeight){
                PlaySound(fail);
                circle.x = (screenWidth / 2);
                circle.y = (screenHeight / 2);
                lives -= 1;
                pause = true;
            }


        }



        // Draw
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawRectangle(player.x, player.y, player.width, player.height, RED);
            DrawCircle(circle.x, circle.y, circle.radius, BLUE);
            DrawBricks();
            if (pause) DrawText("paused: press P", 10,10, 25, BLACK);
            DrawText(TextFormat("%i", score), screenWidth - 20, 10, 15, BLACK);
            DrawText(TextFormat("lives: %i", lives), screenWidth/2 , 10, 15, BLACK);

            if (lives == 0){
                DrawText("YOU LOST", screenWidth / 2 , screenHeight / 2, 30, BLACK);
                player.x = (screenWidth / 2.0);
                player.y = 590;
                velocity = 0;
                circle.speed.x = 0;
                circle.speed.y = 0;
            }
            
            if (score == maxBricks) {
                DrawText("YOU WON", screenWidth / 2 , screenHeight / 2, 30, BLACK);
                SetSoundVolume(won, 0.4f);
                PlaySound(won);
                player.x = (screenWidth / 2.0);
                player.y = 590;
                velocity = 0;
                circle.speed.x = 0;
                circle.speed.y = 0;
            }
            
        EndDrawing();
    }

    UnloadSound(fail);
    UnloadSound(hit);
    UnloadSound(won);
    UnloadSound(impact);
        
    CloseAudioDevice();

    CloseWindow();        

    return 0;
}


void InitBricks(void){
    int gap = 5;

    for (int i = 0; i < 10; i++){
        for (int j = 0; j<10; j++){
            brick[i][j].rec = (Rectangle){
                j * (60 + gap) + 30,
                i * (10+ gap) + 60,
                60, 10 
            };
            brick[i][j].is_active = true;
        }
    }

}


void DrawBricks(void){

    for (int i = 0; i < 10; i++){
        for (int j = 0; j<10; j++){
            if (brick[i][j].is_active){
                DrawRectangle(brick[i][j].rec.x, brick[i][j].rec.y, brick[i][j].rec.width, brick[i][j].rec.height, GREEN);
            }

        }
    }

}
