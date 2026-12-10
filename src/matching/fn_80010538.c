typedef signed char s8;
typedef signed short s16;

typedef struct Fn80010538Slot {
    char pad_0[8];
    s8 state_8;
    char pad_9[7];
} Fn80010538Slot;

typedef struct Fn80010538Record {
    char pad_0[8];
    s16 delta_8;
    char pad_A[0xAA];
    s16 value_B4;
} Fn80010538Record;

extern Fn80010538Slot battle_slots[];
extern Fn80010538Record *battle_members[];

void battle_slot_advance_accumulator(s16 index) {
    int state = battle_slots[index].state_8;
    Fn80010538Record *record;

    if (state == 0) {
        return;
    }
    if (state == 4) {
        return;
    }

    record = battle_members[index];
    record->value_B4 += record->delta_8;
}
