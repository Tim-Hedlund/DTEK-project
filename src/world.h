//Tim

#pragma once
#include <stdint.h>

#define CHUNK_SIZE   7
#define WORLD_W      35   // 5 chunks bred
#define WORLD_H      21   // 3 chunks hög
#define WORLD_STRIDE 64   // Power-of-2 row width >= 35 (y << 6)

#define PLAYER_START_X 17
#define PLAYER_START_Y 1

//Render regler
#define TILE_EMPTY       0x00
#define TILE_LOW_BARRIER 0x01 // Jump obstacle
#define TILE_HIGH_BEAM   0x02 // Duck obstacle
#define TILE_WALL_FLAG   0x80 // Bit 7 set = solid wall
#define TILE_WALL(tex)   (TILE_WALL_FLAG | ((tex) & 0x7F))

//Player regler
#define RULE_DEAD        0
#define RULE_JUMP        (1 << 0)
#define RULE_DUCK        (1 << 1)
#define RULE_TURN_LEFT   (1 << 2)
#define RULE_TURN_RIGHT  (1 << 3)
#define RULE_STRAIGHT    (1 << 4)



typedef enum {
    DIR_NORTH = 0, // Straight ahead (+Y)
    DIR_EAST  = 1, // Right turn     (+X)
    DIR_WEST  = 2  // Left turn      (-X)
} Direction;

typedef struct {
    uint8_t visuals[WORLD_H][WORLD_STRIDE];
    uint8_t rules[WORLD_H][WORLD_STRIDE];

    // Pre-rolled chunk queue
    uint8_t  cur_id;
    uint8_t  branch_id[3];
    uint8_t  far_id[3];
    uint32_t rng_state;
    uint32_t chunks_cleared;
} World;

void world_init(World *world, uint32_t seed);
void world_advance(World *world, Direction exit_dir);

static inline uint8_t world_get_visual(const World *world, int x, int y) {
    if ((unsigned)x >= WORLD_W || (unsigned)y >= WORLD_H) return TILE_WALL(0);
    return world->visuals[y][x];
}

static inline uint8_t world_get_rule(const World *world, int x, int y) {
    if ((unsigned)x >= WORLD_W || (unsigned)y >= WORLD_H) return RULE_DEAD;
    return world->rules[y][x];
}