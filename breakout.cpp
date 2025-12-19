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
            // Перезагружаем текущий уровень без смещения (offset 0)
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
    ClearBackground(BLACK);

    if (game_state == menu_state) {
        // 1. Рисуем цветную надпись BREAKOUT (буква за буквой)
        const char* title = "BREAKOUT";
        int startX = 320; // Сместил немного левее, чтобы влезло крупно
        int startY = 150;
        int fontSize = 120; // Сделал больше
        Color colors[] = { RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE, MAGENTA, GOLD };

        for (int i = 0; i < 8; i++) {
            char buf[2] = { title[i], '\0' };
            // Рисуем каждую букву своим цветом
            DrawText(buf, startX + (i * 85), startY, fontSize, colors[i]);
        }

        // 2. Цветная линия под заголовком (как на фото)
        for (int i = 0; i < 8; i++) {
            DrawRectangle(startX + (i * 85), startY + 130, 80, 10, colors[i]);
        }

        // 3. Увеличенные надписи кнопок
        DrawText("PLAY", 480, 420, 40, YELLOW); // Размер 40 вместо 30
        DrawText("EXIT", 530, 490, 30, GRAY);    // Размер 30 вместо 20

        // Детали (линии по бокам от надписи, как на референсе)
        DrawRectangle(380, 435, 80, 5, RAYWHITE);
        DrawRectangle(820, 435, 80, 5, RAYWHITE);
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
        DrawText("PRESS ENTER TO RETRY", 480, 420, 25, RAYWHITE);
    }
    // ... остальной код (victory_state)

    EndDrawing();
}

int main()
{
    // 1. Инициализация окна
    InitWindow(1280, 720, "Simple Breakout");
    SetTargetFPS(60);

    // 2. Инициализация ресурсов (ВАЖЕН ПОРЯДОК)
    load_sounds();   // Здесь внутри InitAudioDevice()
    load_fonts();
    load_textures();

    current_level_index = 0; // Начинаем с первого уровня
    load_level(0);

    // 3. Игровой цикл
    while (!WindowShouldClose()) {
        update();
        draw();
    }

    // 4. Очистка
    unload_sounds();
    unload_level();
    unload_textures();
    unload_fonts();
    CloseWindow();

    return 0;
}