#include "assets.h"
#include "ball.h"
#include "game.h"
#include "graphics.h"
#include "level.h"
#include "paddle.h"
#include "raylib.h"

void update()
{

    if (game_state == menu_state) {
        if (IsKeyPressed(KEY_ENTER)) {
            game_state = in_game_state;
        }
    }
    else if (game_state == in_game_state) {
        if (IsKeyPressed(KEY_ESCAPE)) game_state = paused_state;

        if (IsKeyPressed(KEY_N)) {
            load_level(1);
            ball_vel = { ball_launch_vel_mag, -ball_launch_vel_mag };
            TraceLog(LOG_INFO, "LEVEL CHANGED TO: %d", current_level_index + 1);
        }

        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) move_paddle(-paddle_speed);
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move_paddle(paddle_speed);

        move_ball();

        if (!is_ball_inside_level()) {
            PlaySound(lose_sound);
            game_state = game_over_state;
        } else if (current_level_blocks == 0) {
            load_level(1);
            PlaySound(win_sound);
        }
    }
    else if (game_state == game_over_state) {
        if (IsKeyPressed(KEY_ENTER)) {
            load_level(0);
            game_state = in_game_state;
        }
    }
    else if (game_state == victory_state || game_state == paused_state) {
        if (IsKeyPressed(KEY_ENTER)) game_state = menu_state;
    }

}

void draw()
{
    BeginDrawing();
    ClearBackground({ 140, 110, 70, 255 });

    int brickW = 100;
    int brickH = 50;
    int offset = 0;

    for (int y = 0; y < GetScreenHeight(); y += brickH + 4) {
        if ((y / (brickH + 4)) % 2 == 0) offset = 0;
        else offset = brickW / 2;

        for (int x = -offset; x < GetScreenWidth(); x += brickW + 4) {
            DrawRectangle(x, y, brickW, brickH, { 180, 150, 100, 255 });
            DrawRectangle(x, y, brickW, 2, { 200, 170, 120, 255 });
        }
    }

    DrawRectangle(160, 0, 15, GetScreenHeight(), { 110, 90, 60, 255 });
    DrawRectangle(GetScreenWidth() - 175, 0, 15, GetScreenHeight(), { 110, 90, 60, 255 });


    if (game_state == menu_state) {
        const char* title = "BREAKOUT";
        int startX = 280;
        int startY = 150;
        int fontSize = 120;

        Color colors[] = {
            { 140, 110, 70, 255 }, { 160, 130, 85, 255 },
            { 180, 150, 100, 255 }, { 150, 120, 80, 255 },
            { 170, 140, 95, 255 }, { 130, 100, 60, 255 },
            { 160, 130, 85, 255 }, { 140, 110, 70, 255 }
        };

        Color jointColor = { 80, 60, 40, 255 };

        for (int i = 0; i < 8; i++) {
            char buf[2] = { title[i], '\0' };
            int letterX = startX + (i * 90);

            DrawRectangle(letterX - 5, startY - 5, 85, 110, colors[i]);
            DrawRectangleLinesEx({ (float)letterX - 5, (float)startY - 5, 85, 110 }, 3, jointColor);

            DrawText(buf, letterX + 13, startY + 3, fontSize, jointColor);
            DrawText(buf, letterX + 10, startY, fontSize, { 50, 40, 30, 255 });

            DrawRectangle(letterX - 5, startY + 130, 85, 20, colors[(i + 1) % 8]);
            DrawRectangleLinesEx({ (float)letterX - 5, (float)startY + 130, 85, 20 }, 2, jointColor);
        }


        int torchL_X = 60;  //левый факел
        int torchL_Y = 280;

        DrawRectangle(torchL_X, torchL_Y, 30, 120, { 50, 35, 15, 255 });
        DrawRectangle(torchL_X - 8, torchL_Y, 46, 25, { 30, 25, 10, 255 }); //рукоятка

        DrawRectangle(torchL_X - 15, torchL_Y - 60, 60, 65, { 255, 80, 0, 255 });
        DrawRectangle(torchL_X - 5, torchL_Y - 45, 40, 45, { 255, 160, 0, 255 });
        DrawRectangle(torchL_X + 5, torchL_Y - 30, 20, 25, { 255, 255, 130, 255 }); //сам огонь

        DrawCircleGradient(torchL_X + 15, torchL_Y - 20, 180, { 255, 130, 40, 90 }, { 0, 0, 0, 0 }); //свечение



        int torchR_X = GetScreenWidth() - 110; //правый факел
        int torchR_Y = 280;

        DrawRectangle(torchR_X, torchR_Y, 30, 120, { 50, 35, 15, 255 });
        DrawRectangle(torchR_X - 8, torchR_Y, 46, 25, { 30, 25, 10, 255 });

        DrawRectangle(torchR_X - 15, torchR_Y - 60, 60, 65, { 255, 80, 0, 255 });
        DrawRectangle(torchR_X - 5, torchR_Y - 45, 40, 45, { 255, 160, 0, 255 });
        DrawRectangle(torchR_X + 5, torchR_Y - 30, 20, 25, { 255, 255, 130, 255 });

        DrawCircleGradient(torchR_X + 15, torchR_Y - 20, 180, { 255, 130, 40, 90 }, { 0, 0, 0, 0 });


        DrawText("PLAY", 520, 420, 40, GOLD);
        DrawText("EXIT", 530, 490, 30, { 100, 100, 100, 255 });

        DrawRectangle(380, 435, 80, 5, GOLD);
        DrawRectangle(820, 435, 80, 5, GOLD);

    }
    else if (game_state == in_game_state) {
        draw_level();
        draw_paddle();
        draw_ball();
        draw_ui();
    }
    else if (game_state == game_over_state) {
        draw_level();
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.8f));
        DrawText("GAME OVER", 420, 300, 80, RED);
        DrawText("PRESS ENTER TO RETRY", 480, 420, 25, GOLD);
    }

    EndDrawing();
}

int main()
{
    InitWindow(1280, 720, "Simple Breakout");
    SetTargetFPS(60);

    load_sounds();
    load_fonts();
    load_textures();

    current_level_index = 0;
    load_level(0);

    while (!WindowShouldClose()) {
        update();
        draw();
    }

    unload_sounds();
    unload_level();
    unload_textures();
    unload_fonts();
    CloseWindow();

    return 0;
}