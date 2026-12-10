typedef unsigned int u32;

extern unsigned char screen_transition_grid[0x1C];
extern unsigned char screen_transition_wave[0x1C];
extern void screen_transition_release(void);
extern void *memset(void *destination, int value, u32 size);

void screen_transition_release_and_clear(void) {
    screen_transition_release();
    memset(screen_transition_grid, 0, sizeof(screen_transition_grid));
    memset(screen_transition_wave, 0, sizeof(screen_transition_wave));
}
