typedef struct {
    short field_0;
    short field_2;
    char pad4[4];
    int field_8;
} BattleEffectHandlerKind3132ObjInput;

typedef struct {
    char pad0[0x14];
    int field_14;
    int field_18;
} BattleEffectHandlerKind3132ObjState;

extern BattleEffectHandlerKind3132ObjState* battle_members[];
extern void battle_slot_update_low_value_flag(short index);

/*
 * Effect handler for kinds 31/32 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Capped add of the amount to +0x14
 * (max +0x18), battle_slot_update_low_value_flag, then effect+0x2 = 0x1E.
 */
void battle_effect_handler_kind_31_32(BattleEffectHandlerKind3132ObjInput* input, short index) {
    BattleEffectHandlerKind3132ObjState* state;
    int max;
    int value;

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
