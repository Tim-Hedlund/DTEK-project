//Endast Rufus

#include "player.h"
#include "hardware.h"

#define SPEED_STEP (FIX_ONE / 7680)  
#define INVULN_FRAMES 45
#define DODGE_FRAMES 20
#define TURN_SPEED    (ANGLE_90 / 8)

void player_init(Player *p) {
    p->cam.x = INT_TO_FIX(PLAYER_START_X) + FIX_HALF;
    p->cam.y = INT_TO_FIX(PLAYER_START_Y) + FIX_HALF;
    p->cam.z = 0;
    p->cam.angle = 0;
    p->speed = PLAYER_BASE_SPEED;
    p->score = 0;
    p->health = PLAYER_MAX_HEALTH;
    p->invuln_timer = 0;
    p->action = ACTION_RUN;
    p->action_timer = 0;
    p->is_turning = 0;
    p->target_angle = 0;
    p->turn_step = 0;
    p->turned = 0;
}

void player_damage(Player *p, int amount){
    if (p->invuln_timer > 0) return;

    p->health -= amount;
    if (p->health < 0) p->health = 0;
    p->invuln_timer = INVULN_FRAMES;
}

int player_is_alive(const Player *p){
    return p->health > 0;
}

void player_update(Player *p, World *world){
    if(p->invuln_timer > 0){
        p->invuln_timer--;
    }

    if (p->is_turning) {
        p->cam.z = 0;   
        p->action_timer = 1;
        p->cam.angle = (p->cam.angle + p->turn_step) & ANGLE_MASK;
        if (p->cam.angle == p->target_angle) {
            p->is_turning = 0;
        }
        return;
    }
    int gx = FIX_TO_INT(p->cam.x);
    int gy = FIX_TO_INT(p->cam.y);
    uint8_t rule = world_get_rule(world, gx, gy);

    if(hardware_btn_down() && !p->turned){
        int sw = hardware_get_switch(9);
        
        if(sw && (rule & RULE_TURN_LEFT)){
            p->cam.x = INT_TO_FIX(gx) + FIX_HALF;
            p->cam.y = INT_TO_FIX(gy) + FIX_HALF;
            p->target_angle = (p->cam.angle - ANGLE_90) & ANGLE_MASK;
            p->turn_step = -TURN_SPEED;
            p->is_turning = 1;
            p->turned = 1;
            return;
        } else if(!sw && (rule & RULE_TURN_RIGHT)){
            p->cam.x = INT_TO_FIX(gx) + FIX_HALF;
            p->cam.y = INT_TO_FIX(gy) + FIX_HALF;
            p->target_angle = (p->cam.angle + ANGLE_90) & ANGLE_MASK;
            p->turn_step = TURN_SPEED;
            p->is_turning = 1;
            p->turned = 1;
            return;
        } else if(p->action == ACTION_RUN){
            if(sw){
                p->action = ACTION_JUMP;
                p->action_timer = DODGE_FRAMES;
                p->cam.z = FIX_HALF / 2;
            } else {
                p->action = ACTION_DUCK;
                p->action_timer = DODGE_FRAMES;
                p->cam.z = -FIX_HALF / 2;
            }
        }
    }
    if(p->action != ACTION_RUN){
        p->action_timer--;
        if(p->action_timer <= 0){
            p->action = ACTION_RUN;
            p->cam.z = 0;   
        }
    }

    p->cam.x += fix_mul(fix_sin(p->cam.angle), p->speed);
    p->cam.y += fix_mul(fix_cos(p->cam.angle), p->speed);

    gx = FIX_TO_INT(p->cam.x);
    gy = FIX_TO_INT(p->cam.y);

    if(gy >= CHUNK_SIZE){
        world_advance(world, DIR_NORTH);
        p->cam.y -= INT_TO_FIX(CHUNK_SIZE);
        p->score++;
        p->turned = 0;
    } else if(gx >= CHUNK_SIZE * 3){
        world_advance(world, DIR_EAST);
        p->cam.x = INT_TO_FIX(PLAYER_START_X) + FIX_HALF;
        p->cam.y = FIX_HALF;
        p->cam.angle = 0;
        p->score++;
        p->turned = 0;
    } else if(gx < CHUNK_SIZE * 2){
        world_advance(world, DIR_WEST);
        p->cam.x = INT_TO_FIX(PLAYER_START_X) + FIX_HALF;
        p->cam.y = FIX_HALF;
        p->cam.angle = 0;
        p->score++;
        p->turned = 0;        
    }

    p->speed += SPEED_STEP;
    if (p->speed > PLAYER_MAX_SPEED) {
        p->speed = PLAYER_MAX_SPEED;
    }

    gx = FIX_TO_INT(p->cam.x);
    gy = FIX_TO_INT(p->cam.y);
    rule = world_get_rule(world, gx, gy);

    if (rule == RULE_DEAD){
        p->health = 0;
    } else if(!(rule & RULE_STRAIGHT)){
        if ((rule & RULE_JUMP) && p->action != ACTION_JUMP){
            player_damage(p, 1);
        } else if((rule & RULE_DUCK) && p->action != ACTION_DUCK){
            player_damage(p, 1);
        }
    }    
}