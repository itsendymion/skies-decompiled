typedef unsigned int u32;

typedef struct BattleStageFadesResetState {
    u32 value_00;
    u32 value_04;
    u32 flags_08;
    u32 value_0C;
    float value_10;
    float value_14;
} BattleStageFadesResetState;

extern BattleStageFadesResetState battle_stage_state;
extern const float lbl_803485E4;
extern void battle_stage_set_flag_4000000(int enable);

void battle_stage_fades_reset(void) {
    float zero = lbl_803485E4;

    battle_stage_state.value_14 = zero;
    battle_stage_state.flags_08 &= ~0x20000000u;
    battle_stage_state.flags_08 &= ~0x10000000u;
    battle_stage_state.flags_08 &= ~0x80000000u;
    battle_stage_state.flags_08 &= ~0x40000000u;
    battle_stage_state.value_10 = zero;
    battle_stage_set_flag_4000000(0);
}
