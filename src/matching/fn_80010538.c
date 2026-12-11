typedef signed char s8;
typedef signed short s16;

typedef struct BattleSlotAdvanceAccumulatorSlot {
    char pad_0[8];
    s8 state_8;
    char pad_9[7];
} BattleSlotAdvanceAccumulatorSlot;

typedef struct BattleSlotAdvanceAccumulatorRecord {
    char pad_0[8];
    s16 delta_8;
    char pad_A[0xAA];
    s16 value_B4;
} BattleSlotAdvanceAccumulatorRecord;

extern BattleSlotAdvanceAccumulatorSlot battle_slots[];
extern BattleSlotAdvanceAccumulatorRecord *battle_members[];

void battle_slot_advance_accumulator(s16 index) {
    int state = battle_slots[index].state_8;
    BattleSlotAdvanceAccumulatorRecord *record;

    if (state == 0) {
        return;
    }
    if (state == 4) {
        return;
    }

    record = battle_members[index];
    record->value_B4 += record->delta_8;
}
