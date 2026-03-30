//ADDED LIVES
//LIVES RESET
//DESIGNED COURT
//DESIGNED BALL

#include "raylib.h"   
#include <stdio.h>

int main(void) {
    // sizing
    const int screenWidth = 1400;
    const int screenHeight = 750;
    InitWindow(screenWidth, screenHeight, "Raylib - Bouncy Ball");

    // this is for the ball 
    Vector2 ballPosition = { (float)screenWidth/2, (float)screenHeight/2 };
    Vector2 ballSpeed = { 4.0f, 4.0f };
    int ballRadius = 15;

    // for the paddle
    Rectangle paddle = { screenWidth / 2 - 50, screenHeight - 40, 100, 15 };

    int score = 0;
    int lives = 3; // * ADD LIVES
    bool paused = true;
    bool gameOver = false;

    SetTargetFPS(60); // Standardize the speed to 60 frames per second

    //  Game Loop
    while (!WindowShouldClose()) {
        //  Inputs
        if (IsKeyPressed(KEY_S)) paused = false;
        if (IsKeyPressed(KEY_P)) paused = true;
        if (IsKeyPressed(KEY_R) && gameOver) {

            // Reset Game
            ballPosition = (Vector2){ (float)screenWidth/2, (float)screenHeight/2 };
            ballSpeed = (Vector2){ 4.0f, 4.0f };
            score = 0;
            lives = 3; // * ADDED LIVES RESET
            gameOver = false;
            paused = true;
        }

        if (!paused && !gameOver) {
            // Paddle follows mouse
            paddle.x = GetMouseX() - paddle.width / 2;

            // Move Ball
            ballPosition.x += ballSpeed.x;
            ballPosition.y += ballSpeed.y;

            // Wall Bouncing (Left, Right, Top)
            if (ballPosition.x >= (screenWidth - ballRadius) || ballPosition.x <= ballRadius) ballSpeed.x *= -1.0f;
            if (ballPosition.y <= ballRadius) ballSpeed.y *= -1.0f;

            // Paddle Collision
            if (CheckCollisionCircleRec(ballPosition, ballRadius, paddle)) {
                ballSpeed.y *= -1.0f;
                ballPosition.y = paddle.y - ballRadius; // Snap to top of paddle
                score++;
                ballSpeed.x *= 1.1f; // Speed goes up by 10%
                ballSpeed.y *= 1.1f;
            }

            // if i lose * CHANGED THE LOSE CODITION
            if (ballPosition.y > screenHeight) {
            lives--;

            if (lives <= 0) {
                gameOver = true;
            } else {
                ballPosition = (Vector2){ (float)screenWidth/2, (float)screenHeight/2 };
                ballSpeed = (Vector2){ 4.0f, 4.0f };
                paused = true;
            }
        }
        }
        // GIVE IT A GREEN GRASS LOOK*
                Color courtGreen = (Color){ 34, 139, 34, 255 };   
                Color lineColor = WHITE;
                Color tennisYellow = (Color){ 240, 240, 120, 255 };

        //  drawing 
        BeginDrawing();
            // background lines
        ClearBackground(courtGreen);

        //  TENNIS COURT LINES *
        int margin = 100;

        // outer boundary
        DrawRectangleLines(margin, margin, screenWidth - 2*margin, screenHeight - 2*margin, lineColor);

        // net line (middle)
        DrawLine(screenWidth/2, margin, screenWidth/2, screenHeight - margin, lineColor);

        // service boxes
        DrawLine(margin, screenHeight/2, screenWidth - margin, screenHeight/2, lineColor);

        // center service lines
        DrawLine(screenWidth/2, margin, screenWidth/2, screenHeight/2, lineColor);
        DrawLine(screenWidth/2, screenHeight/2, screenWidth/2, screenHeight - margin, lineColor);

            if (gameOver) {
                DrawText("GAME OVER", screenWidth/2 - 100, screenHeight/2 - 20, 40, RED);
                DrawText(TextFormat("Score: %i - Press R to Restart", score), screenWidth/2 - 120, screenHeight/2 + 30, 20, DARKGRAY);
            } else {
        // TENNIS BALL DESIGN *
        DrawCircleV(ballPosition, ballRadius, tennisYellow);

        // tennis ball design
        DrawCircleLines(ballPosition.x - ballRadius/3, ballPosition.y, ballRadius, WHITE);
        DrawCircleLines(ballPosition.x + ballRadius/3, ballPosition.y, ballRadius, WHITE);
                DrawRectangleRec(paddle, DARKGRAY);

                // SHOW LIVES ON SCREEN *
                DrawText(TextFormat("Lives: %i", lives), 10, 35, 20, DARKGRAY); // 10 pixels from the left
                                                                                // 35 pixels from the top
                
                if (paused) DrawText("Press 'S' to Start / 'P' to Pause", screenWidth/2 - 150, screenHeight/2, 20, LIGHTGRAY);
            }
        EndDrawing();
    }

    // 3. De-Initialization
    CloseWindow();

    return 0;
}