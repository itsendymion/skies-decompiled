typedef struct {
    short field_0;
    short field_2;
    char pad4[4];
    int field_8;
} BattleEffectHealAndClearStatusesInput;

typedef struct {
    char pad0[0x14];
    int field_14;
    int field_18;
    int flags_1c;
} BattleEffectHealAndClearStatusesState;

extern BattleEffectHealAndClearStatusesState* battle_members[];
extern void battle_slot_update_low_value_flag(short index);

void battle_effect_heal_and_clear_statuses(BattleEffectHealAndClearStatusesInput* input, short index) {
    int value;
    BattleEffectHealAndClearStatusesState* state;
    int max;

    battle_members[index]->flags_1c &= 0x8;
    state = battle_members[index];
    value = state->field_14;
    value += input->field_8;
    max = state->field_18;
    if (max < value) {
        value = max;
    }
    state->field_14 = value;
    battle_slot_update_low_value_flag(index);
    input->field_2 = 0x1e;
}
