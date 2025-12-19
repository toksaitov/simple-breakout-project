#include "assets.h"
#include "ball.h"
#include "game.h"
#include "graphics.h"
#include "level.h"
#include "paddle.h"

#include "raylib.h"

void update()
{
    // TODO

    if (IsKeyPressed(KEY_ESCAPE)) {
        game_state = paused_state;
    }
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        move_paddle(-paddle_speed);
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        move_paddle(paddle_speed);
    }
    move_ball();
    if (!is_ball_inside_level()) {
        load_level();
        PlaySound(lose_sound);
    } else if (current_level_blocks == 0) {
        load_level(1);
        PlaySound(win_sound);
    }
}

void draw()
{
    // TODO

    draw_level();
    draw_paddle();
    draw_ball();
    draw_ui();
}

GameState game_state = menu_state; // Начальное состояние

int main() {
    InitWindow(screen_width, screen_height, "My Breakout");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // ЛОГИКА ПЕРЕКЛЮЧЕНИЯ
        if (game_state == menu_state) {
            if (IsKeyPressed(KEY_ENTER)) game_state = in_game_state;
        }

        // ОТРИСОВКА
        BeginDrawing();
        ClearBackground(BLACK);

        switch (game_state) {
        case menu_state:
            // Вызываем отрисовку меню (код из прошлого сообщения)
            draw_menu();
            break;

        case in_game_state:
            // Тут вызываем отрисовку игры
            // draw_level();
            // draw_paddle();
            // draw_ball();
            break;

        case game_over_state:
            DrawText("GAME OVER", 400, 300, 50, RED);
            break;
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
