#include <raylib.h>
#include "Game.h"
#include<iostream>
double lastUpdateTime = 0;
bool Eventtrigger(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}
int main()
{
    // Color BACK = {220, 220, 220};
    InitWindow(500, 620, "TETRIS");
    SetTargetFPS(69);
    Game game = Game();
    Font font = LoadFontEx("Font/SD.ttf", 40, 0, 0);
    while(WindowShouldClose() == false){
        UpdateMusicStream(game.music);
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTextEx(font, "score", {349, 18}, 40, 2, GRAY);
        DrawTextEx(font, "score", {346, 15}, 40, 2, WHITE);
        DrawTextEx(font, "next", {349, 178}, 40, 2, GRAY);
        DrawTextEx(font, "next", {346, 175}, 40, 2, WHITE);
        
        if(game.gameOver){
            DrawTextEx(font, "GAME OVER", {327, 450}, 33, 2, RED);
            DrawTextEx(font, "GAME OVER", {324, 447}, 33, 2, WHITE);
        }
        DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, WHITE);
        DrawRectangleRounded({320, 215, 170, 180}, 0.3, 6, WHITE);
        char scoreTT[10];
        sprintf(scoreTT, "%d", game.score);
        Vector2 textSize = MeasureTextEx(font, scoreTT, 38, 2);
        DrawTextEx(font, scoreTT, {320 + (170 - textSize.x)/2, 65}, 38,2, BLACK); 
        game.handleInput();
        if(Eventtrigger(0.2)){
            game.MoveBlockDown();
        }
        game.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}