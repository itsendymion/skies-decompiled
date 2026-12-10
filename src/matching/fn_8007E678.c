typedef unsigned int u32;

/* Sets bit 0x800 in state[0] and stores 0x800 in state[2]; the first
   argument is unused. */
void battle_state_set_bit_800(int unused, u32 *state) {
    u32 value = state[0];
    u32 mask = 0x800;

    value |= mask;
    state[0] = value;
    state[2] = mask;
}
