#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "player.h"
#include "difficulty.h"

int main(void)
{
    Game *g = calloc(1, sizeof *g);
    assert(g != NULL);
    g->width = 80;
    g->height = 24;
    g->base_y = 22;
    g->difficulty = DIFF_NORMAL;
    g->diff = difficulty_get(DIFF_NORMAL);

    player_init(g);
    int start_x = g->player.x;
    int start_y = g->player.y;

    player_move(g, -100, -100);
    assert(g->player.x >= 4);
    assert(g->player.y >= 2);
    player_move(g, 100, 100);
    assert(g->player.x <= g->width - 5);
    assert(g->player.y <= g->base_y - 7);

    g->player.rapidfire = RAPID_FRAMES;
    g->player.cooldown = 0;
    player_fire(g);
    assert(g->player.cooldown == 2);
    assert(g->stats.shots == 1);

    free(g);
    puts("player: OK");
    (void)start_x;
    (void)start_y;
    return 0;
}
