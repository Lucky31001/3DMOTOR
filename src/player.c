#include<math.h>
#include"player.h"
#include"utils.h"
#include"map.h"

void rotate_vector( t_vector *vector, double angle){
    double old_x = vector->x;
    vector->x = vector->x * cos(angle) - vector->y * sin(angle);
    vector->y = old_x * sin(angle) + vector->y * cos(angle);
}

t_vector get_rayDir(t_vector dir, t_vector plane, int colone){
    double cameraX = colone * 2 / (float)MAX_COLLUMN - 1;
    double rayDirX = dir.x + plane.x * cameraX;
    double rayDirY = dir.y + plane.y * cameraX;
    t_vector raycast = { .x = rayDirX, .y = rayDirY};
    return raycast;
}

void build_player(t_game_state *game_state){
    t_vector pos = { .x = MAP_WIDTH/2 + 0.5, .y = MAP_HEIGHT/2 + 0.5};
    game_state->player->pos = pos;

    t_vector dir = { .x = 1, .y = 0};
    game_state->player->dir = dir;

    t_vector plane = { .x = -dir.y * NORME_PLANE, .y = dir.x * NORME_PLANE };
    game_state->player->plane = plane;
}

void rotate_player(t_game_state *game_state, double angle){
    
    rotate_vector(&game_state->player->dir, angle);
    rotate_vector(&game_state->player->plane, angle);
}

void move_player(t_game_state *game_state, double deplacement){

    double wanted_player_pos_x = game_state->player->pos.x + game_state->player->dir.x * deplacement;
    double wanted_player_pos_y = game_state->player->pos.y + game_state->player->dir.y * deplacement;

    if (!is_wall(game_state, game_state->player->pos.x, wanted_player_pos_y)){
        game_state->player->pos.y = wanted_player_pos_y;
    }
    if (!is_wall(game_state, wanted_player_pos_x, game_state->player->pos.y)){
        game_state->player->pos.x = wanted_player_pos_x;
    }
    
}