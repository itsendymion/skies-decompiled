typedef unsigned int u32;

typedef struct BattleStageSetFlag4000000State {
    char pad_0[0x8];
    u32 flags;
} BattleStageSetFlag4000000State;

extern BattleStageSetFlag4000000State battle_stage_state;

/* Sets (enable != 0) or clears flag 0x04000000 in battle_stage_state.flags. */
void battle_stage_set_flag_4000000(int enable) {
    if (enable != 0) {
        battle_stage_state.flags |= 0x04000000u;
    } else {
        battle_stage_state.flags &= ~0x04000000u;
    }
}
