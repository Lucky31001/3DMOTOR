#ifndef UTILS_H
#define UTILS_H

#define MAP_WIDTH 16
#define MAP_HEIGHT 10
#define MAX_SCREEN_WIDHT 80

#define NORME_PLANE 0.66

#define MOVE 1

#include<termios.h>
#include<stdbool.h>

typedef struct s_vector
{
    double x;
    double y;
} t_vector;

typedef struct s_hit {
    int posX;
    int posY;
    int side;      /* 0 : ligne verticale (x) franchie, 1 : ligne horizontale (y) */
    double dist;
} t_hit;

typedef struct s_player
{
    t_vector pos;
    t_vector dir;
    t_vector plane;
} t_player;

typedef struct s_game_state
{
    int map[MAP_HEIGHT][MAP_WIDTH];
    t_player *player;
} t_game_state;

typedef struct s_terminal
{
    struct termios origin;
    struct termios custom;
    bool success;
} t_terminal;

typedef enum e_wall{
    VOID,
    WALL
} t_wall;

typedef enum e_game_input{
    UP = 'Z',
    LEFT = 'Q',
    DOWN = 'S',
    RIGHT = 'D',
    EXIT = 'X',
} t_game_input;

#endif