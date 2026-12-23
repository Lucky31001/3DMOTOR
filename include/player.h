#ifndef PLAYER_H
#define PLAYER_H

#include"utils.h"

void build_player(t_game_state *game_state);

void rotate_player(t_game_state *game_input, double angle);

void move_player(t_game_state *game_state, double deplacement);

void rotate_vector( t_vector *vector, double angle);

t_vector get_rayDir(t_vector dir, t_vector plane, int colone);

t_hit raycast(t_game_state *game_state, t_vector rayDir);
#endif