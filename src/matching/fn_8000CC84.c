typedef unsigned int u32;

typedef struct FlagState {
    char pad0[0x8];
    u32 flags;
} FlagState;

extern FlagState battle_stage_state;

/* Sets (enable == 1) or clears flag 0x01000000 in battle_stage_state + 0x8. */
void battle_stage_set_flag_1000000(int enable) {
    if (enable == 1) {
        battle_stage_state.flags |= 0x01000000u;
    } else {
        battle_stage_state.flags &= ~0x01000000u;
    }
}
