typedef unsigned int u32;
typedef struct BattleStageStartFadeBit31State {
    char pad_0[0x8];
    u32 flags;
    char pad_C[0x4];
    float value_10;
} BattleStageStartFadeBit31State;

extern BattleStageStartFadeBit31State battle_stage_state;
extern float lbl_80348AC0;

/* Starts the battle_stage_state mode bit 31 unless it or bit 30 is active
   (returns 2 or 1). Otherwise sets bit 31 and value_10 = -1.0f / (arg0 &
   0xFFFF), then returns 0. Caller: battle_command_task_four_timed_actions. */
int battle_stage_start_fade_bit31(u32 arg0) {
    BattleStageStartFadeBit31State *state = &battle_stage_state;
    u32 flags = state->flags;

    if (flags & 0x80000000u) {
        return 2;
    }
    if (flags & 0x40000000u) {
        return 1;
    }

    arg0 &= 0xffffu;
    state->flags = flags | 0x80000000u;
    state->value_10 = lbl_80348AC0 / (float)arg0;
    return 0;
}
