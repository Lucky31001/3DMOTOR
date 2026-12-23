#include<stdio.h>
#include<stdbool.h>
#include"map.h"
#include"utils.h"
#include"player.h"
#include <math.h>

void build_map(t_game_state *game_state){
    for(int y = 0; y < MAP_HEIGHT; y++){
        for(int x = 0; x < MAP_WIDTH; x++){
            if ((y == 0 || y == MAP_HEIGHT - 1) || (x == 0 || x == MAP_WIDTH - 1)){
                game_state->map[y][x] = WALL;
            }
            else {
                game_state->map[y][x] = VOID;
            }
        }
    }

    game_state->map[6][11] = WALL;
    game_state->map[5][6] = WALL;
    game_state->map[8][8] = WALL;
    game_state->map[3][8] = WALL;
    game_state->map[5][11] = WALL;
}

void print_map(t_game_state *game_state){
    printf("            ¤-> +\n         |\n         v\n         +\n\n");

    int player_pos_x = (int)floor(game_state->player->pos.x);
    int player_pos_y = (int)floor(game_state->player->pos.y);
    for(int y = 0; y < MAP_HEIGHT; y++){
        for(int x = 0; x < MAP_WIDTH; x++){
            if (game_state->map[y][x] == 1){
                printf("#");
            }
            else if (x == player_pos_x && y == player_pos_y )
            {
                if (fabs(game_state->player->dir.x) > fabs(game_state->player->dir.y))
                {
                    if (game_state->player->dir.x < 0 ){
                        printf("<");
                    }
                    else {
                        printf(">");
                    }
                }
                else
                {
                    if (game_state->player->dir.y < 0){
                        printf("^");
                    }
                    else
                    {
                        printf("V");
                    }
                }
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    printf("\nposition = (%.2f, %.2f)\n", game_state->player->pos.x, game_state->player->pos.y);
    printf("=====================================================================================\n");
    
    printf("direction = (%.2f, %.2f)\n", game_state->player->dir.x, game_state->player->dir.y);
    printf("plane = (%.2f, %.2f)\n", game_state->player->plane.x, game_state->player->plane.y);
    printf("=====================================================================================\n");

    printf("longueur de la direction = %.2f\n", sqrt(game_state->player->dir.x * game_state->player->dir.x + game_state->player->dir.y * game_state->player->dir.y));
    printf("longueur de la l'écrans = %.2f\n", sqrt(game_state->player->plane.x * game_state->player->plane.x + game_state->player->plane.y * game_state->player->plane.y));
    printf("=====================================================================================\n");

    t_vector rayDirStart = get_rayDir(game_state->player->dir, game_state->player->plane, 0);
    t_vector rayDirMid = get_rayDir(game_state->player->dir, game_state->player->plane, MAX_SCREEN_WIDHT/2);
    t_vector rayDirEnd = get_rayDir(game_state->player->dir, game_state->player->plane, MAX_SCREEN_WIDHT - 1);

    printf("direction du rayon au début de l'écrans = (%.2f, %.2f)\n", rayDirStart.x, rayDirStart.y);
    printf("direction du rayon au milieux sur l'écrans = (%.2f, %.2f)\n", rayDirMid.x, rayDirMid.y);
    printf("direction du rayon a la fin de l'écrans = (%.2f, %.2f)\n", rayDirEnd.x, rayDirEnd.y);
    printf("=====================================================================================\n");

    t_hit hit = raycast(game_state, rayDirMid);
    printf("position du prochain mur = (%d, %d) / side = %d / distance = %.2f \n", hit.posX, hit.posY, hit.side, hit.dist);
}

bool is_wall(t_game_state *game_state, double x, double y){
    if ((x < 0 || x >= MAP_WIDTH) || (y < 0 || y >= MAP_HEIGHT)) return true;
    return game_state->map[(int)floor(y)][(int)floor(x)] == WALL;
}