typedef signed short s16;
typedef unsigned char u8;

typedef struct BattlePieceTaskIdleThenReleaseData {
    s16 index;
    char pad_02[0x4A];
    int value_4C;
    u8 state_50;
} BattlePieceTaskIdleThenReleaseData;

typedef struct BattlePieceTaskIdleThenReleaseObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattlePieceTaskIdleThenReleaseData* data;
} BattlePieceTaskIdleThenReleaseObject;

typedef struct BattlePieceTaskIdleThenReleaseSlot {
    int value_00;
    char pad_04[0xC];
} BattlePieceTaskIdleThenReleaseSlot;

extern BattlePieceTaskIdleThenReleaseSlot battle_slots[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_interrupt(BattlePieceTaskIdleThenReleaseObject* object);
extern void battle_slot_pick_idle_state(s16 index, int value);

/* Slot task: selects idle mode 2, waits for it, then releases the slot.
   State 20 (entered externally) reapplies the saved state. */
void battle_piece_task_idle_then_release(BattlePieceTaskIdleThenReleaseObject* object) {
    BattlePieceTaskIdleThenReleaseData* data;
    s16 index;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        battle_slot_pick_idle_state(index, 2);
        data->value_4C = battle_slots[index].value_00;
        data->state_50 = 0;
        object->state = 1;
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 2) != 0) {
            data->state_50 = 1;
            object->state = 2;
        }
        break;

    case 2:
        battle_piece_task_interrupt(object);
        break;

    case 20:
        if (battle_slot_readiness_filter(index, 0x12) != 0) {
            battle_slot_pick_idle_state(index, data->value_4C);
            object->state = 1;
        }
        break;
    }
}
