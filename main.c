#include "include/raylib.h"

#ifdef PLATFORM_WEB
    #include <emscripten/emscripten.h>
#endif /* ifdef PLATFORM_WEB */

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

const int screenWidth = 800;
const int screenHeight = 600;
const int maxBricks = 100;

Bricks brick[10][10] = {0};

float velocity = 0;
bool pause = true;
int score = 0;
int highScore = 0;
int lives = 3;
bool wonPlayed = false;
bool gameOver = false;
bool portal = false;

Rectangle player1 = {
    .x = (screenWidth / 2.0f),
    .y = 585,
    .width = 50,
    .height = 15
};

Rectangle player2 = {
    .x = (screenWidth / 2.0f),
    .y = 0,
    .width = 50,
    .height = 15
};

Circle circle = {
    .radius = 6,
    .speed = {.x = 200.0f, .y = 200.0f},
    .x = (screenWidth / 2),
    .y = (screenHeight / 2) + 50
};

Sound fail;
Sound won;
Sound hit;
Sound impact;

Color ballColor;
Color playerColor;

void DrawBricks(void);
void InitBricks(void);
void UpdateGame(void);
void ResetGame(void);
void PortalMode(void);

int main(void){

    InitWindow(screenWidth, screenHeight, "breakout");

    InitAudioDevice();

    SetTargetFPS(60);
    InitBricks();
    fail = LoadSound("sounds/fail.wav");
    won = LoadSound("sounds/powerup.wav");
    hit = LoadSound("sounds/laser_hit.wav");
    impact = LoadSound("sounds/impact.wav");

    #ifdef PLATFORM_WEB
       emscripten_set_main_loop(UpdateGame, 0, 1); 
    #else 
        while (!WindowShouldClose()) {
            UpdateGame();
        }
        UnloadSound(fail);
        UnloadSound(hit);
        UnloadSound(won);
        UnloadSound(impact);

        CloseAudioDevice();

        CloseWindow();        
    #endif /* ifdef PLATFORM_WEB */
    return 0;
}

void InitBricks(void){
    int gap = 5;

    for (int i = 0; i < 10; i++){
        for (int j = 0; j<10; j++){
            brick[i][j].rec = (Rectangle){
                60 + (j * (60 + gap)) ,
                200 + (i * (10+ gap)) ,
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
void UpdateGame(void){
    // Main game loop
        float dt = GetFrameTime();
        
        if (IsKeyPressed(KEY_P)) pause = !pause;
        else pause; 

        if (!pause){

            if (IsKeyDown(KEY_A)) velocity -= 1500.0f *dt; 
            if (IsKeyDown(KEY_D)) velocity += 1500.0f *dt;

            player1.x += velocity * dt;

            if (player1.x + player1.width >= screenWidth){
                velocity = 0;
                player1.x = screenWidth - player1.width;
            }

            if (player1.x <= 0){
                velocity = 0;
                player1.x = 0;
            }
            player2.x += velocity * dt;

            if (player2.x + player2.width >= screenWidth){
                velocity = 0;
                player2.x = screenWidth - player2.width;
            }

            if (player2.x <= 0){
                velocity = 0;
                player2.x = 0;
            }

            if ((!IsKeyDown(KEY_A)) && (!IsKeyDown(KEY_D))) {
                velocity *= 0.0;
            }

            circle.x += circle.speed.x *dt ;
            circle.y += circle.speed.y *dt ;

            bool collision1 = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, player1);
            bool collision2 = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, player2);
            if (collision1){
                circle.speed.y *= -1;
                PlaySound(hit);
            }
            if (collision2){
                circle.speed.y *= -1;
                PlaySound(hit);
            }

            for (int i = 0; i < 10; i++){
                for (int j = 0; j<10; j++){
                    if (brick[i][j].is_active){
                        bool collision = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, brick[i][j].rec);
                        if (collision){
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

            if (circle.y + circle.radius >= screenHeight || circle.y < circle.radius){
                PlaySound(fail);
                circle.x = (screenWidth / 2);
                circle.y = (screenHeight / 2) + 50;
                lives -= 1;
                pause = true;
            }
            
            if (IsKeyPressed(KEY_SPACE)) portal = !portal;
            else portal; 
            
            if (portal) {
                PortalMode();             
            }
        }
        if (lives == 0) {
            gameOver = true;
        }
        if (gameOver) {
            pause;
            if (IsKeyPressed(KEY_R)) {
                ResetGame();
            }
        }
        
        if (score == maxBricks) {
            if (IsKeyPressed(KEY_R)) {
                ResetGame();
            }
        }
        
        if (score > highScore) highScore = score;


        // Draw
        BeginDrawing();
            ClearBackground(RAYWHITE);

            if (portal) {
                playerColor = YELLOW;   
            }
            else {
                playerColor = RED;
            }

            DrawRectangle(player1.x, player1.y, player1.width, player1.height, playerColor);
            DrawRectangle(player2.x, player2.y, player2.width, player2.height, playerColor);
            if (score <= 10) ballColor = BLUE;
            if (score <= 100 && score > 10) ballColor = RED;
            DrawCircle(circle.x, circle.y, circle.radius, ballColor);
            DrawBricks();
            if (pause && !gameOver) DrawText("paused: press P", 10,10, 25, BLACK);
            DrawText(TextFormat("%i", score), screenWidth - 20, 10, 15, BLACK);
            DrawText(TextFormat("lives: %i", lives), screenWidth/2 , 10, 15, BLACK);

            if (gameOver){
                ClearBackground(RAYWHITE);
                DrawText("YOU LOST", screenWidth / 2 - 100, screenHeight / 2, 30, BLACK);
                DrawText(TextFormat("High Score: %i", highScore), screenWidth / 2 - 100, screenHeight / 2 - 100, 30, BLACK);
                DrawText("press [r] to restart", 10,10, 25, BLACK);
                player1.x = (screenWidth / 2.0);
                player1.y = 585;
                player2.x = (screenWidth / 2.0);
                player2.y = 0;
                velocity = 0;
            }
            
            if (score == maxBricks) {
                ClearBackground(RAYWHITE);
                DrawText("YOU WON", screenWidth / 2 , screenHeight / 2, 30, BLACK);
                if (!wonPlayed) {
                    SetSoundVolume(won, 0.4f);
                    PlaySound(won);
                    wonPlayed = true;
                }
                player1.x = (screenWidth / 2.0);
                player1.y = 585;
                velocity = 0;
                player2.x = (screenWidth / 2.0);
                player2.y = 0;
            }
            
        EndDrawing();
}

void ResetGame(void){
    player1.x = screenWidth / 2;
    player1.y = 585;
    player2.x = screenWidth / 2;
    player2.y = 0;
    pause = true;
    circle.x = (screenWidth / 2);
    circle.y = (screenHeight / 2)+ 50;
    score = 0;
    gameOver = false;
    lives = 3;
    InitBricks();
}

void PortalMode(void){
    bool collision1 = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, player1);
    bool collision2 = CheckCollisionCircleRec((Vector2){circle.x, circle.y}, circle.radius, player2);

    if (collision1) {
        circle.y = player2.y + player2.height + circle.radius; 
        circle.speed.y *= -1;
    }
    if (collision2) {
        circle.y = player1.y - circle.radius; 
        circle.speed.y *= -1;
    }
}
