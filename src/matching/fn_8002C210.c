typedef struct {
    char pad0[0x8];
    int value_delta;
} Fn8002C210State;

typedef struct {
    char pad0[0x1c];
    unsigned int flags;
    char pad1[0xde];
    signed char value;
    signed char max_value;
} Fn8002C210Record;

typedef struct {
    char pad0[0x24];
    void* sub;
} Fn8002C210Entry;

typedef struct {
    char pad0[0x44];
    short timer;
} Fn8002C210Sub;

extern Fn8002C210Entry* battle_piece_tasks[];
extern Fn8002C210Record* battle_members[];

/*
 * Effect handler for kind 77 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Capped add of the amount to s8
 * +0xFE (max +0xFF), sets flags 0x10|0x4 and arms the slot timer (0x30).
 */
void battle_effect_handler_kind_77(Fn8002C210State* state, short index) {
    Fn8002C210Record* record;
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
    battle_members[index]->flags |= 0x10;
    battle_members[index]->flags |= 0x4;
    ((Fn8002C210Sub*)battle_piece_tasks[index]->sub)->timer = 0x30;
}
