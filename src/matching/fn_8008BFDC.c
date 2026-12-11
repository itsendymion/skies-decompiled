typedef signed short s16;
typedef unsigned char u8;

typedef struct BattlePieceTaskWaitAndRebuildData {
    s16 index;
    char pad_02[0x4A];
    int value_4C;
    u8 state_50;
} BattlePieceTaskWaitAndRebuildData;

typedef struct BattlePieceTaskWaitAndRebuildObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattlePieceTaskWaitAndRebuildData* data;
} BattlePieceTaskWaitAndRebuildObject;

typedef struct BattlePieceTaskWaitAndRebuildSlot {
    int value_00;
    char pad_04[9];
    u8 field_0D;
    char pad_0E[2];
} BattlePieceTaskWaitAndRebuildSlot;

extern BattlePieceTaskWaitAndRebuildSlot battle_slots[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_interrupt(BattlePieceTaskWaitAndRebuildObject* object);
extern void battle_slot_pick_idle_state(s16 index, int value);
extern int battle_board_pick_first_candidate(int index, int value);

/* Slot task: reapplies the saved slot state (battle_slot_pick_idle_state), waits, then
   stores the first entry of the rebuilt work list in the slot's +0x0D and
   releases the slot. State 20 is entered externally. */
void battle_piece_task_wait_and_rebuild(BattlePieceTaskWaitAndRebuildObject* object) {
    BattlePieceTaskWaitAndRebuildData* data;
    s16 index;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            data->value_4C = battle_slots[index].value_00;
            battle_slot_pick_idle_state(index, data->value_4C);
            data->state_50 = 0;
            object->state = 1;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            data->state_50 = 1;
            object->state = 2;
        }
        break;

    case 2:
        /* Work-list mode 2 for slots 0..3, 1 otherwise. */
        battle_slots[index].field_0D = battle_board_pick_first_candidate(index, (index < 4) + 1);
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
