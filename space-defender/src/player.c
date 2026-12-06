#include "player.h"
#include "bullet.h"
#include "effects.h"

void player_init(Game *g)
{
    Player *p = &g->player;
    p->x = g->width / 2;
    p->y = g->base_y - 7;
    p->lives = g->diff->lives;
    p->bombs = g->diff->bombs;
    p->score = 0;
    p->cooldown = 0;
    p->shield = 0;
    p->multishot = 0;
    p->rapidfire = 0;
    p->invuln = 0;
    p->moving_up = 0;
}

void player_move(Game *g, int dx, int dy)
{
    int nx = g->player.x + dx;
    int ny = g->player.y + dy;
    if (nx < 4)
        nx = 4;
    if (nx > g->width - 5)
        nx = g->width - 5;
    if (ny < 2)
        ny = 2;
    if (ny > g->base_y - 7)
        ny = g->base_y - 7;
    g->player.x = nx;
    g->player.y = ny;
    if (dy < 0)
        g->player.moving_up = 10;
}

static void fire_one(Game *g, int x, int dx)
{
    bullet_fire(g->player_bullets, MAX_PLAYER_BULLETS, x, g->player.y - 1, dx, -1, 1);
    g->stats.shots++;
}

void player_fire(Game *g)
{
    Player *p = &g->player;
    if (p->cooldown > 0)
        return;
    p->cooldown = p->rapidfire > 0 ? 2 : SHOOT_COOLDOWN;

    fire_one(g, p->x, 0);
    if (p->multishot > 0) {
        fire_one(g, p->x - 1, -1);
        fire_one(g, p->x + 1,  1);
    }
}

void player_update(Game *g)
{
    Player *p = &g->player;
    if (p->cooldown > 0)  p->cooldown--;
    if (p->shield > 0)    p->shield--;
    if (p->multishot > 0) p->multishot--;
    if (p->rapidfire > 0) p->rapidfire--;
    if (p->moving_up > 0) p->moving_up--;
    if (p->invuln > 0)    p->invuln--;

    if (g->autofire)
        player_fire(g);
}

void player_hit(Game *g)
{
    Player *p = &g->player;
    if (p->shield > 0 || p->invuln > 0)
        return;
    p->lives--;
    p->invuln = INVULN_FRAMES;
    g->streak = 0;
    explosion_add(g, p->x, p->y);
}
