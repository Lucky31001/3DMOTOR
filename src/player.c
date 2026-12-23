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
    double cameraX = colone * 2 / (double)MAX_SCREEN_WIDHT - 1;
    double rayDirX = dir.x + plane.x * cameraX;
    double rayDirY = dir.y + plane.y * cameraX;
    t_vector raycast = { .x = rayDirX, .y = rayDirY};
    return raycast;
}

t_hit raycast(t_game_state *game_state, t_vector rayDir){
    t_hit hit = { .posX = (int)floor(game_state->player->pos.x),
        .posY = (int)floor(game_state->player->pos.y)};
    
    double deltaDistX = rayDir.x != 0 ? fabs( 1 / rayDir.x ) : INFINITY;
    double deltaDistY = rayDir.y != 0 ? fabs( 1 / rayDir.y ) : INFINITY;

    double sideDistX = 0;
    double sideDistY = 0;
    int stepX = 0;
    int stepY = 0;

    if (rayDir.x < 0){
        sideDistX = (game_state->player->pos.x - floor(game_state->player->pos.x)) * deltaDistX;
        stepX = -1;
    }
    else{
        sideDistX = (floor(game_state->player->pos.x + 1) - game_state->player->pos.x) * deltaDistX;
        stepX = 1;
    }
    if (rayDir.y < 0){
        sideDistY = (game_state->player->pos.y - floor(game_state->player->pos.y)) * deltaDistY;
        stepY = -1;
    }
    else{
        sideDistY = (floor(game_state->player->pos.y + 1) - game_state->player->pos.y) * deltaDistY;
        stepY = 1;
    }

    while (!is_wall(game_state, hit.posX, hit.posY)){
        if (sideDistX < sideDistY){
            sideDistX += deltaDistX;
            hit.posX += stepX;
            hit.side = 0;
        }
        else{
            sideDistY += deltaDistY;
            hit.posY += stepY;
            hit.side = 1;
        }
    }
    hit.dist = hit.side ? sideDistY - deltaDistY : sideDistX - deltaDistX;

    return hit;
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

void build_player(t_game_state *game_state){
    t_vector pos = { .x = MAP_WIDTH/2 + 0.5, .y = MAP_HEIGHT/2 + 0.5};
    game_state->player->pos = pos;

    t_vector dir = { .x = 1, .y = 0};
    game_state->player->dir = dir;

    t_vector plane = { .x = -dir.y * NORME_PLANE, .y = dir.x * NORME_PLANE };
    game_state->player->plane = plane;
}