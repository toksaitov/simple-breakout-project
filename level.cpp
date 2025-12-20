#include "level.h"
#include "ball.h"
#include "game.h"
#include "graphics.h"
#include "paddle.h"
#include "raylib.h"

char* current_level_data = nullptr;

void load_level(const int offset)
{

    current_level_index += offset;

    if (current_level_index >= level_count) {
        game_state = victory_state;
        current_level_index = 0;
        return;
    }
    if (current_level_index < 0) current_level_index = 0;


    const size_t rows = levels[current_level_index].rows;
    const size_t columns = levels[current_level_index].columns;

    if (current_level_data != nullptr) {
        delete[] current_level_data;
        current_level_data = nullptr;
    }

    current_level_blocks = 0;
    current_level_data = new char[rows * columns];

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            current_level_data[row * columns + column] = levels[current_level_index].data[row * columns + column];
            if (current_level_data[row * columns + column] == BLOCKS) {
                ++current_level_blocks;
            }
            current_level_data[row * columns + column] = levels[current_level_index].data[row * columns + column];
            if (current_level_data[row * columns + column] == BLOCKS ||
                current_level_data[row * columns + column] == SECRET) {
                ++current_level_blocks;
                }
        }
    }

    current_level = { rows, columns, current_level_data };
    current_level.rows = rows;
    current_level.columns = columns;
    current_level.data = current_level_data;

    spawn_ball();
    spawn_paddle();
    derive_graphics_metrics();
}

void unload_level()
{
    if (current_level_data != nullptr) {
        delete[] current_level_data;
        current_level_data = nullptr;
    }
}

bool is_inside_level(const int row, const int column)
{
    return row >= 0 && row < (int)current_level.rows && column >= 0 && column < (int)current_level.columns;
}

char& get_level_cell(const size_t row, const size_t column)
{
    return current_level.data[row * current_level.columns + column];
}

void set_level_cell(const size_t row, const size_t column, const char cell)
{
    get_level_cell(row, column) = cell;
}

bool is_colliding_with_level_cell(const Vector2 pos, const Vector2 size, const char cell)
{
    const Rectangle hitbox = { pos.x, pos.y, size.x, size.y };
    for (int row = static_cast<int>(pos.y); row <= static_cast<int>(pos.y + size.y); ++row) {
        for (int column = static_cast<int>(pos.x); column <= static_cast<int>(pos.x + size.x); ++column) {
            if (!is_inside_level(row, column)) continue;
            if (get_level_cell(row, column) == cell) {
                Rectangle block_hitbox = { (float)column, (float)row, 1.0f, 1.0f };
                if (CheckCollisionRecs(hitbox, block_hitbox)) return true;
            }
        }
    }
    return false;
}

char& get_colliding_level_cell(const Vector2 pos, const Vector2 size, const char look_for)
{
    for (int row = static_cast<int>(pos.y); row <= static_cast<int>(pos.y + size.y); ++row) {
        for (int column = static_cast<int>(pos.x); column <= static_cast<int>(pos.x + size.x); ++column) {
            if (!is_inside_level(row, column)) continue;
            if (get_level_cell(row, column) == look_for) {
                Rectangle block_hitbox = { (float)column, (float)row, 1.0f, 1.0f };
                if (CheckCollisionRecs({pos.x, pos.y, size.x, size.y}, block_hitbox))
                    return get_level_cell(row, column);
            }
        }
    }
    return get_level_cell(0, 0);
}