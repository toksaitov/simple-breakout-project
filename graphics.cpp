#include "graphics.h"
#include "assets.h"
#include "ball.h"
#include "level.h"
#include "paddle.h"
#include "raylib.h"
#include <cmath>
#include <iostream>
#include <string>

extern Vector2 crossbow_arrow_pos;
extern Vector2 shuriken_pos;
extern float shuriken_rotation;

struct Text {
    std::string str;
    Vector2 position = { 0.50f, 0.50f };
    float size = 32.0f;
    Color color = WHITE;
    float spacing = 4.0f;
    Font* font = nullptr;
};

constexpr float cell_scale = 0.6f;
constexpr float screen_scale_divisor = 700.0f;

constexpr size_t victory_ball_launch_degree_offset = 3;
constexpr size_t victory_balls_count = 360 / victory_ball_launch_degree_offset;
constexpr float victory_balls_speed = 7.0f;
constexpr float victory_balls_size = 3.0f;

Vector2 screen_size;
float screen_scale;
float cell_size;
Vector2 shift_to_center;

Vector2 victory_balls_pos[victory_balls_count];
Vector2 victory_balls_vel[victory_balls_count];

size_t game_frame = 0;

void draw_image(const Texture2D& image, const float x, const float y, const float width, const float height)
{
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(image.width), static_cast<float>(image.height) };
    const Rectangle destination = { x, y, width, height };
    DrawTexturePro(image, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

void draw_image(const Texture2D& image, const float x, const float y, const float size)
{
    draw_image(image, x, y, size, size);
}

void draw_sprite(sprite& sprite, const float x, const float y, const float width, const float height)
{
    draw_image(sprite.frames[sprite.frame_index], x, y, width, height);

    if (sprite.prev_game_frame == game_frame) {
        return;
    }
    if (sprite.frames_skipped < sprite.frames_to_skip) {
        ++sprite.frames_skipped;
    } else {
        sprite.frames_skipped = 0;

        ++sprite.frame_index;
        if (sprite.frame_index >= sprite.frame_count) {
            sprite.frame_index = sprite.loop ? 0 : sprite.frame_count - 1;
        }
    }
    sprite.prev_game_frame = game_frame;
}

void draw_sprite(sprite& sprite, const float x, const float y, const float size)
{
    draw_sprite(sprite, x, y, size, size);
}

void draw_text(const Text& text)
{
    const auto [x, y] = MeasureTextEx(*text.font, text.str.c_str(), text.size * screen_scale, text.spacing);
    const Vector2 pos = {
        screen_size.x * text.position.x - 0.5f * x,
        screen_size.y * text.position.y - 0.5f * y
    };
    DrawTextEx(*text.font, text.str.c_str(), pos, y, text.spacing, text.color);
}

void derive_graphics_metrics()
{
    screen_size.x = static_cast<float>(GetScreenWidth());
    screen_size.y = static_cast<float>(GetScreenHeight());

    cell_size = std::min(screen_size.x / static_cast<float>(current_level.columns), screen_size.y / static_cast<float>(current_level.rows));
    screen_scale = std::min(screen_size.x, screen_size.y) / screen_scale_divisor;

    const float level_width = static_cast<float>(current_level.columns) * cell_size;
    const float level_height = static_cast<float>(current_level.rows) * cell_size;
    shift_to_center = {
        (screen_size.x - level_width) * 0.5f,
        (screen_size.y - level_height)
    };
}

void draw_menu()
{
    ClearBackground({ 140, 110, 70, 255});

    const Text game_title = {
        "Breakout",
        { 0.50f, 0.50f },
        200.0f,
        { 101, 67, 33, 255 },
        4.0f,
        &menu_font
    };
    draw_text(game_title);

    const Text game_subtitle = {
        "Press Enter to Start",
        { 0.50f, 0.65f },
        32.0f,
        BLACK,
        4.0f,
        &menu_font
    };
    draw_text(game_subtitle);
}

void draw_ui()
{
    const Text level_counter = {
        "LEVEL " + std::to_string(current_level_index + 1),
        { 0.5f, 0.05f },
        48.0f,
        BLACK,
        4.0f,
        &menu_font
    };
    draw_text(level_counter);
}

void draw_level()
{
    for (size_t row = 0; row < current_level.rows; ++row) {
        for (size_t column = 0; column < current_level.columns; ++column) {
            const char data = current_level.data[row * current_level.columns + column];
            const float x = shift_to_center.x + static_cast<float>(column) * cell_size;
            const float y = shift_to_center.y + static_cast<float>(row) * cell_size;

            switch (data) {
            case WALL: {

                float x = shift_to_center.x + column * cell_size;

                float y = shift_to_center.y + row * cell_size;

                DrawRectangle(x, y, cell_size, cell_size, BROWN);
                DrawRectangleLinesEx({ x, y, (float)cell_size, (float)cell_size }, 1, BROWN);

                DrawLine(x, y + cell_size / 3, x + cell_size, y + cell_size / 3, BLACK);
                DrawLine(x, y + 2 * cell_size / 3, x + cell_size, y + 2 * cell_size / 3, BLACK);
                DrawLine(x + cell_size / 2, y, x + cell_size / 2, y + cell_size / 3, BLACK);
                DrawLine(x + cell_size / 4, y + cell_size / 3, x + cell_size / 4, y + 2 * cell_size / 3, BLACK);
                DrawLine(x + 3 * cell_size / 4, y + cell_size / 3, x + 3 * cell_size / 4, y + 2 * cell_size / 3, BLACK);

                break;
            }
            case SHURIKEN: {
                float sX = shuriken_pos.x * cell_size + shift_to_center.x + cell_size / 2.0f;
                float sY = shuriken_pos.y * cell_size + shift_to_center.y + cell_size / 2.0f;

                DrawPoly({ sX, sY }, 4, cell_size * 0.5f, shuriken_rotation, {192, 192, 192, 255});
                DrawPoly({ sX, sY }, 4, cell_size * 0.5f, shuriken_rotation + 45.0f, GRAY);

                DrawCircle((int)sX, (int)sY, 4, BLACK);
                break;
            }
            case CROSSBOW: {
                float cX = x + cell_size / 2.0f;
                float cY = y + cell_size / 2.0f;

                // арбалет
                DrawRectangle((int)cX - 10, (int)y, 20, (int)cell_size, DARKGRAY); //ствол
                DrawCircleSectorLines({cX, cY}, cell_size * 0.7f, 40, 140, 10, WHITE); // дуга

                if (crossbow_arrow_pos.y > -1.0f) {
                    float arrowX = crossbow_arrow_pos.x * cell_size + shift_to_center.x;
                    float arrowY = crossbow_arrow_pos.y * cell_size + shift_to_center.y;

                    DrawCircle((int)arrowX, (int)arrowY, 10, YELLOW); // наконечник стрелы
                    DrawLineEx({arrowX, arrowY}, {arrowX, arrowY - 15}, 4, RED); // хвост
                }
                break;
            }
            case TELEPORT: {
                float centerX = x + cell_size / 2;
                float centerY = y + cell_size / 2;
                float radiusX = cell_size * 0.25f;
                float radiusY = cell_size * 0.45f;

                DrawEllipse(centerX, centerY, radiusX + 2, radiusY + 2, VIOLET);
                DrawEllipse(centerX, centerY, radiusX, radiusY, BLUE);
                DrawEllipse(centerX, centerY, radiusX * 0.5f, radiusY * 0.7f, PURPLE);
                break;
            }
            case BOMB: {
                float centerX = x + cell_size / 2;
                float centerY = y + cell_size / 2 + 2;
                float radius = cell_size * 0.35f;

                DrawLineEx({centerX, centerY - radius}, {centerX + 5, centerY - radius - 8}, 2, BLACK);

                DrawRectangle(centerX + 3, centerY - radius - 12, 6, 6, YELLOW);
                DrawRectangle(centerX + 5, centerY - radius - 10, 2, 2, RED);
                DrawCircle(centerX, centerY, radius, { 45, 50, 55, 255 });
                DrawRectangle(centerX - 5, centerY - radius - 2, 10, 4, { 30, 35, 40, 255 });
                DrawEllipse(centerX - radius * 0.4f, centerY - radius * 0.4f, radius * 0.2f, radius * 0.3f, { 255, 255, 255, 180 });
                DrawCircleLines(centerX, centerY, radius, BLACK);

                break;
            }
            case SECRET: {

                float x = shift_to_center.x + column * cell_size;

                float y = shift_to_center.y + row * cell_size;

                DrawRectangle(x, y, cell_size, cell_size, BROWN);
                DrawRectangleLinesEx({ x, y, (float)cell_size, (float)cell_size }, 1, BROWN);

                DrawLine(x, y + cell_size / 3, x + cell_size, y + cell_size / 3, BLACK);
                DrawLine(x, y + 2 * cell_size / 3, x + cell_size, y + 2 * cell_size / 3, BLACK);
                DrawLine(x + cell_size / 2, y, x + cell_size / 2, y + cell_size / 3, BLACK);
                DrawLine(x + cell_size / 4, y + cell_size / 3, x + cell_size / 4, y + 2 * cell_size / 3, BLACK);
                DrawLine(x + 3 * cell_size / 4, y + cell_size / 3, x + 3 * cell_size / 4, y + 2 * cell_size / 3, BLACK);
                break;
            }
            case BLOCKS:
                DrawRectangle(x, y, cell_size, cell_size, { 230, 180, 50, 255 });
                DrawRectangleLinesEx({ (float)x, (float)y, (float)cell_size, (float)cell_size }, 2, { 100, 70, 20, 255 });
                DrawRectangle(x + 2, y + 2, cell_size - 4, 4, { 255, 230, 150, 200 });
                DrawRectangle(x + 2, y + cell_size - 6, cell_size - 4, 4, { 160, 110, 30, 255 });
                break;
            default:;
            }
        }
    }
}

void draw_frame()
{
    BeginDrawing();
    ClearBackground({140, 110, 70, 255});

    draw_level();
    draw_paddle();
    draw_ball();

    if (game_state == game_over_state) {
        float bX = shift_to_center.x + ball_pos.x * cell_size + cell_size / 2;
        float bY = shift_to_center.y + ball_pos.y * cell_size + cell_size / 2;

        // Рисуем несколько кругов для эффекта вспышки
        DrawCircle(bX, bY, cell_size * 1.5f, { 255, 200, 0, 150 }); // Оранжевый свет
        DrawCircle(bX, bY, cell_size * 0.8f, { 255, 255, 255, 200 }); // Белое ядро
    }

    EndDrawing();
}

void draw_paddle()
{
    float x = shift_to_center.x + paddle_pos.x * cell_size;
    float y = shift_to_center.y + paddle_pos.y * cell_size;
    DrawRectangle(x, y, paddle_size.x * cell_size, paddle_size.y * cell_size, { 100, 80, 50, 255 });
}

void draw_ball()
{
    float x = shift_to_center.x + ball_pos.x * cell_size + cell_size / 2;
    float y = shift_to_center.y + ball_pos.y * cell_size + cell_size / 2;
    DrawCircle(x, y, ball_radius * cell_size, WHITE);
}

void draw_pause_menu()
{
    ClearBackground({ 245, 222, 179, 255 });
    draw_text({ "PAUSED", { 0.5f, 0.5f }, 50.0f, BLACK, 4.0f, &menu_font });
}

void init_victory_menu()
{
    for (size_t i = 0; i < victory_balls_count; ++i) {
        victory_balls_pos[i] = { screen_size.x / 2, screen_size.y / 2 };
        victory_balls_vel[i] = {
            std::cos(static_cast<float>(i * victory_ball_launch_degree_offset)) * victory_balls_speed,
            std::sin(static_cast<float>(i * victory_ball_launch_degree_offset)) * victory_balls_speed
        };
    }
}

void animate_victory_menu()
{
    for (size_t i = 0; i < victory_balls_count; ++i) {
        if (victory_balls_pos[i].x + victory_balls_vel[i].x > screen_size.x || victory_balls_pos[i].x + victory_balls_vel[i].x < 0) {
            victory_balls_vel[i].x *= -1.0f;
        }
        if (victory_balls_pos[i].y + victory_balls_vel[i].y > screen_size.y || victory_balls_pos[i].y + victory_balls_vel[i].y < 0) {
            victory_balls_vel[i].y *= -1.0f;
        }
        victory_balls_pos[i].x += victory_balls_vel[i].x;
        victory_balls_pos[i].y += victory_balls_vel[i].y;
    }
}

void draw_victory_menu()
{
    animate_victory_menu();
    ClearBackground({ 245, 222, 179, 255 });
    for (const auto& [x, y] : victory_balls_pos)
        DrawCircle(x, y, victory_balls_size, BLACK);
    draw_text({ "VICTORY", { 0.5f, 0.5f }, 100.0f, { 165, 42, 42, 255 }, 4.0f, &menu_font });
}