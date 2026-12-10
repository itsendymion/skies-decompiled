typedef struct {
    short field_0;
    short field_2;
    char pad4[4];
    int field_8;
} Fn8002CBF8Input;

typedef struct {
    char pad0[0x14];
    int field_14;
    int field_18;
    int flags_1c;
} Fn8002CBF8State;

extern Fn8002CBF8State* battle_members[];
extern void battle_slot_update_low_value_flag(short index);

void battle_effect_heal_and_clear_statuses(Fn8002CBF8Input* input, short index) {
    int value;
    Fn8002CBF8State* state;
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
