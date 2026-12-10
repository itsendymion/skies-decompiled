typedef struct {
    short field_0;
    short field_2;
    char pad4[4];
    int field_8;
} Obj8002DBA8Input;

typedef struct {
    char pad0[0x14];
    int field_14;
    int field_18;
} Obj8002DBA8State;

extern Obj8002DBA8State* battle_members[];
extern void battle_slot_update_low_value_flag(short index);

/*
 * Effect handler for kinds 31/32 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Capped add of the amount to +0x14
 * (max +0x18), battle_slot_update_low_value_flag, then effect+0x2 = 0x1E.
 */
void battle_effect_handler_kind_31_32(Obj8002DBA8Input* input, short index) {
    Obj8002DBA8State* state;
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
