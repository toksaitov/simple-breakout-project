#include "ball.h"
#include "assets.h"
#include "level.h"
#include "paddle.h"

#include "raylib.h"

#include <cmath>
#include <numbers>

Vector2 crossbow_arrow_pos = { -100.0f, -100.0f };
Vector2 crossbow_arrow_vel = { 0.0f, 0.0f };
static double last_shot_time = 0;

Vector2 shuriken_pos = { 1.0f, 2.0f };
float shuriken_speed = 0.0f;
float shuriken_rotation = 0.0f;

void spawn_ball()
{
    for (int column = 0; column < current_level.columns; column++) {
        for (int row = 0; row < current_level.rows; row++) {
            if (get_level_cell(row, column) == BALL) {
                set_level_cell(row, column, VOID);
                ball_pos = { static_cast<float>(column), static_cast<float>(row) };
                constexpr float ball_launch_angle_radians = ball_launch_angle_degrees * (std::numbers::pi_v<float> / 180.0f);
                ball_vel.y = -ball_launch_vel_mag * std::sin(ball_launch_angle_radians);
                ball_vel.x = (rand() % 2 == 0) ? ball_launch_vel_mag * std::cos(ball_launch_angle_radians) : -ball_launch_vel_mag * std::cos(ball_launch_angle_radians);
                goto outer_loop_end;
            }
        }
    }
    for (int r = 0; r < (int)current_level.rows; ++r) {
        for (int c = 0; c < (int)current_level.columns; ++c) {
            // Мяч должен искать символ SYM_BALL из level.h
            if (get_level_cell(r, c) == BALL) {
                ball_pos.x = (float)c;
                ball_pos.y = (float)r;
                set_level_cell(r, c, VOID);
                return;
            }
        }
    }

    for (int r = 0; r < (int)current_level.rows; ++r) {
        for (int c = 0; c < (int)current_level.columns; ++c) {
            if (get_level_cell(r, c) == SHURIKEN) {
                shuriken_pos.x = (float)c;
                shuriken_pos.y = (float)r;
                set_level_cell(r, c, VOID);
            }
        }
    }

outer_loop_end:;
}

void move_ball()
{
    Vector2 next_ball_pos = {
        ball_pos.x + ball_vel.x,
        ball_pos.y + ball_vel.y
    };

    static double shuriken_timer = 0;
    static bool shuriken_moving = false;
    static bool moving_right = true;
    double c_time = GetTime();

    shuriken_rotation += 5.0f;

    if (!shuriken_moving) {
        if (c_time - shuriken_timer >= 7.0) {
            shuriken_moving = true;
            shuriken_timer = c_time;
        }
    } else {

        float target_x = moving_right ? (float)current_level.columns - 2.0f : 1.0f;
        float step = 0.1f;

        if (moving_right) {
            shuriken_pos.x += step;
            if (shuriken_pos.x >= target_x) {
                shuriken_pos.x = target_x;
                shuriken_moving = false;
                moving_right = false;
                shuriken_timer = GetTime();
            }
        } else {
            shuriken_pos.x -= step;
            if (shuriken_pos.x <= target_x) {
                shuriken_pos.x = target_x;
                shuriken_moving = false;
                moving_right = true;
                shuriken_timer = GetTime();
            }
        }
    }

    float s_dx = shuriken_pos.x - ball_pos.x;
    float s_dy = shuriken_pos.y - ball_pos.y;
    if ((s_dx * s_dx + s_dy * s_dy) < 0.6f) {
        game_state = game_over_state;
    }

    double current_time = GetTime();

    if (current_time - last_shot_time >= 3.0) {
        crossbow_arrow_pos.x = (float)current_level.columns / 2.0f;
        crossbow_arrow_pos.y = 0.5f;

        float angle = (float)GetRandomValue(60, 120) * (3.14159f / 180.0f);
        float speed = 0.15f;
        crossbow_arrow_vel.x = cosf(angle) * speed;
        crossbow_arrow_vel.y = sinf(angle) * speed;

        last_shot_time = current_time;
    }

    if (crossbow_arrow_pos.y > -1.0f) {
        crossbow_arrow_pos.x += crossbow_arrow_vel.x;
        crossbow_arrow_pos.y += crossbow_arrow_vel.y;

        float dx = crossbow_arrow_pos.x - ball_pos.x;
        float dy = crossbow_arrow_pos.y - ball_pos.y;
        if ((dx * dx + dy * dy) < 0.8f) {
            game_state = game_over_state;
        }
        if (crossbow_arrow_pos.y > current_level.rows) {
            crossbow_arrow_pos.y = -100.0f;
        }
    }

    if (is_colliding_with_level_cell(next_ball_pos, { 0.4f, 0.4f }, BOMB)) {
        game_state = game_over_state;
        return;
    }

    if (is_colliding_with_level_cell(next_ball_pos, { 0.4f, 0.4f }, TELEPORT)) {
        // Определяем сторону: 0 - лево, 1 - право
        bool isLeft = (ball_pos.x < 1.0f);

        if (isLeft) {
            // Влетел слева -> Вылетает справа
            ball_pos.x = (float)current_level.columns - 1.5f;
            ball_vel.x = -std::abs(ball_vel.x);
        } else {
            ball_pos.x = 1.5f;
            ball_vel.x = std::abs(ball_vel.x);
        }

        ball_pos.y = (float)GetRandomValue(1, (int)current_level.rows - 2);

        return;
    }

    if (is_colliding_with_level_cell(next_ball_pos, ball_size, WALL)) {
        if (is_colliding_with_level_cell({ next_ball_pos.x, ball_pos.y }, ball_size, WALL)) {
            ball_vel.x = -ball_vel.x;
            next_ball_pos.x = std::round(next_ball_pos.x);
        }
        if (is_colliding_with_level_cell({ ball_pos.x, next_ball_pos.y }, ball_size, WALL)) {
            ball_vel.y = -ball_vel.y;
            next_ball_pos.y = std::round(next_ball_pos.y);
        }
    } else if (is_colliding_with_level_cell(next_ball_pos, ball_size, BLOCKS)) {
        char& temp = get_colliding_level_cell(next_ball_pos, ball_size, BLOCKS);

        if (is_colliding_with_level_cell({ next_ball_pos.x, ball_pos.y }, ball_size, BLOCKS)) {
            ball_vel.x = -ball_vel.x;
            next_ball_pos.x = std::round(next_ball_pos.x);
        }
        if (is_colliding_with_level_cell({ ball_pos.x, next_ball_pos.y }, ball_size, BLOCKS)) {
            ball_vel.y = -ball_vel.y;
            next_ball_pos.y = std::round(next_ball_pos.y);
        }

        temp = VOID;
        --current_level_blocks;
    } else if (is_colliding_with_paddle(next_ball_pos, ball_size)) {
        ball_vel.y = -std::abs(ball_vel.y);
    }
    else if (is_colliding_with_level_cell(next_ball_pos, ball_size, BLOCKS) ||
             is_colliding_with_level_cell(next_ball_pos, ball_size, SECRET))
    {
        char hit_type = is_colliding_with_level_cell(next_ball_pos, ball_size, BLOCKS) ? BLOCKS : SECRET;
        char& target_cell = get_colliding_level_cell(next_ball_pos, ball_size, hit_type);

        if (is_colliding_with_level_cell({ next_ball_pos.x, ball_pos.y }, ball_size, hit_type)) {
            ball_vel.x = -ball_vel.x;
        }
        if (is_colliding_with_level_cell({ ball_pos.x, next_ball_pos.y }, ball_size, hit_type)) {
            ball_vel.y = -ball_vel.y;
        }
        if (hit_type == BLOCKS || hit_type == SECRET) {
            target_cell = VOID;
            current_level_blocks--;
        }
        target_cell = VOID;
        --current_level_blocks;
        if (current_level_blocks <= 0) {
            load_level(1);
            return;
        }
    }
    else if (is_colliding_with_level_cell(next_ball_pos, ball_size, WALL)) {
        if (is_colliding_with_level_cell({ next_ball_pos.x, ball_pos.y }, ball_size,WALL)) {
            ball_vel.x = -ball_vel.x;
        }
        if (is_colliding_with_level_cell({ ball_pos.x, next_ball_pos.y }, ball_size, WALL)) {
            ball_vel.y = -ball_vel.y;
        }
    }

    else if (is_colliding_with_level_cell(next_ball_pos, ball_size, TELEPORT)) {
        ball_vel.y = -ball_vel.y;
        ball_pos.x = 5.0f;
        ball_pos.y = 2.0f;

        return;
    }


    ball_pos = next_ball_pos;
}

bool is_ball_inside_level()
{
    return is_inside_level(static_cast<int>(ball_pos.y), static_cast<int>(ball_pos.x));
}
