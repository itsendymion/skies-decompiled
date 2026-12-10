typedef unsigned int u32;

extern u32 game_rand_state;

u32 game_rand(void) {
    u32 value = game_rand_state * 0x41C64E6D + 0x3039;
    game_rand_state = value;
    return (value >> 16) & 0x7FFF;
}
