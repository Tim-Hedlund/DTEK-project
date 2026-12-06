//Rufus

#ifndef PLAYER_H
#define PLAYER_H

#include <stdint.h>
#include "fixmath.h"
#include "renderer.h"
#include "world.h"

#define PLAYER_MAX_HEALTH 3
#define PLAYER_BASE_SPEED  (FIX_ONE / 16)
#define PLAYER_MAX_SPEED (FIX_ONE / 2)

typedef enum {
    ACTION_RUN = 0,
    ACTION_JUMP,
    ACTION_DUCK
} PlayerAction;

typedef struct {
    Camera cam;
    fix_t speed;
    uint32_t score;
    int health;
    int invuln_timer;
    PlayerAction action;
    int action_timer;
    int is_turning;
    int target_angle;
    int turn_step;
    int turned;
} Player;

void player_init(Player *p);
void player_damage(Player *p, int amount);
int player_is_alive(const Player *p);
void player_update(Player *p, World *world);
#endif