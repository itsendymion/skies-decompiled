typedef struct {
    char pad[0x8];
    int value_delta;
} Fn8002C5A4State;

typedef struct {
    char pad[0xfe];
    signed char value;
    signed char max_value;
} Fn8002C5A4Record;

extern Fn8002C5A4Record* battle_members[];

/*
 * Effect handler for kinds 48/49 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Capped add of the amount to s8 +0xFE
 * (max +0xFF).
 */
void battle_effect_handler_kind_48_49(Fn8002C5A4State* state, short index) {
    Fn8002C5A4Record* record;
    int delta;
    short value;
    signed char max_value;

    delta = state->value_delta;
    record = battle_members[index];
    value = record->value;
    max_value = record->max_value;
    value += delta;

    if (max_value < value) {
        value = max_value;
    }
    record->value = value;
}
