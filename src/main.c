#include "hardware.h"
#include "world.h"
#include "fixmath.h"
#include "renderer.h"
#include "dtekv-lib.h"
#include "assets.h"
#include "player.h"

void handle_interrupt(unsigned _irq) {}

typedef enum {
    STATE_TITLE,
    STATE_PLAYING,
    STATE_GAMEOVER
} GameState;

static void print_uint(uint32_t v) {
    char buf[12], out[12];
    int i = 0;
    if (v == 0) {
        print("0");
        return;
    }
    while (v > 0) {
        buf[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    for (int j = 0; j < i; j++) out[j] = buf[i - 1 - j];
    out[i] = '\0';
    print(out);
}

static void print_stat_line(char *label, uint32_t cyc, uint32_t total) {
    uint32_t pct = (total > 0) ? ((cyc * 100u) / total) : 0;
    print(label);
    print_uint(cyc);
    print(" cyc (");
    print_uint(pct);
    print("%)\n");
}

static void update_leds(const Player *p){
    if (hardware_get_switch(5)) {
        int level = 1 + ((p->speed - PLAYER_BASE_SPEED) * 9) / (PLAYER_MAX_SPEED - PLAYER_BASE_SPEED);
        hardware_set_leds(level);
    } else {
        int hp = (p->invuln_timer == 0 || (p->invuln_timer & 4)) ? p->health : 0;
        hardware_set_leds(hp);
    }
}

int main(void) {
    hardware_init();

    World world;
    Player player;
    GameState state = STATE_TITLE;
    uint32_t    frame_count = 0;

    //display main menu/intro screen
    renderer_draw_image(hardware_get_backbuffer(), assets_get_title_screen());
    hardware_swap_buffers();

    while (1) {
        hardware_poll_input();

        switch (state) {
            case STATE_TITLE:
                if (hardware_btn_pressed()) {
                    world_init(&world, hardware_get_cycles());
                    player_init(&player);
                    state = STATE_PLAYING;
                }
                break;
            
            case STATE_PLAYING: {
                player_update(&player, &world);

                if(!player_is_alive(&player)) {
                    state = STATE_GAMEOVER; 
                    break;
                }

                update_leds(&player);

                int theme_id = THEME_BRICK;

                if (hardware_get_switch(4)) {
                    theme_id = THEME_MOSSY;
                }

                RenderStats stats;
                renderer_draw_frame(hardware_get_backbuffer(), &world, &player.cam, theme_id, &stats);
            
                hardware_display_number(player.score);

                //prints frame data every 60 frames
                if ((frame_count++ % 60) == 0) {
                    print("--- Frame Profile ---\n");
                    print_stat_line("BG fill : ", stats.bg_cycles,    stats.total_cycles);
                    print_stat_line("DDA     : ", stats.dda_cycles,   stats.total_cycles);
                    print_stat_line("Draw    : ", stats.draw_cycles,  stats.total_cycles);
                    print_stat_line("Total   : ", stats.total_cycles, stats.total_cycles);
                }

                hardware_swap_buffers();
                break;
            }

            case STATE_GAMEOVER:
                hardware_display_number(player.score);
                hardware_set_leds(0);

                if(hardware_btn_pressed()) {
                    world_init(&world, hardware_get_cycles());
                    player_init(&player);
                    state = STATE_PLAYING;
                }
                break;
        }   
    }
}