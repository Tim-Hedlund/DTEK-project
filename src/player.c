#include "player.h"

#define BASE_SPEED    (FIX_ONE / 16)
#define INVULN_FRAMES 45

void player_init(Player *p) {
    p->cam.x = INT_TO_FIX(PLAYER_START_X) + FIX_HALF;
    p->cam.y = INT_TO_FIX(PLAYER_START_Y) + FIX_HALF;
    p->cam.z = 0;
    p->cam.angle = 0;
    p->speed = BASE_SPEED;
    p->score = 0;
    p->health = PLAYER_MAX_HEALTH;
    p->invuln_timer = 0;
    p->action = ACTION_RUN;
    p->action_timer = 0;
    p->is_turning = 0;
    p->target_angle = 0;
    p->turn_step = 0;
}