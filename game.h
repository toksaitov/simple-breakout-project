#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <vector>

// 1. Настройки экрана
inline const int screen_width = 1280;
inline const int screen_height = 720;

// 2. Состояния игры
enum GameState { menu_state, in_game_state, game_over_state, paused_state, victory_state  };
extern GameState game_state; // Мы объявим её в основном файле

// 3. Цвета
inline Color bg_color = { 160, 190, 210, 255 };    // Серо-голубой
inline Color wall_color = { 20, 50, 100, 255 };   // Темно-синий
inline Color object_color = WHITE;                 // Мяч и платформа

// 4. Уровень
struct Level {
    int rows;
    int cols;
    std::vector<char> data;
};



constexpr char VOID = ' ';
constexpr char WALL = '#';
constexpr char BLOCKS = '@';
constexpr char PADDLE = 'P';
constexpr char BOUNDARY = '!';
constexpr char BALL = '*';

struct level {
    size_t rows = 0, columns = 0;
    char* data = nullptr;
};


inline char level_1_data[] = {
    '#', '#', '#', '#', '#', '#', '#', '#', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', '@', '@', '@', '@', '@', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', '*', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', 'P', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'
};
inline level level_1 = {
    13, 9,
    level_1_data
};

inline char level_2_data[] = {
    '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', '@', ' ', ' ', ' ', '@', ' ', ' ', ' ', '@', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', '@', ' ', ' ', ' ', '@', ' ', ' ', ' ', '@', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', '@', ' ', ' ', ' ', '*', ' ', ' ', ' ', '@', ' ', '#',
    '#', ' ', ' ', ' ', ' ', 'P', ' ', ' ', ' ', ' ', ' ', ' ', '#',
    '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'
};
inline level level_2 = {
    13, 13,
    level_2_data
};

inline constexpr size_t level_count = 2;
inline level levels[level_count] = {
    level_1, level_2
};


#endif // GAME_H
