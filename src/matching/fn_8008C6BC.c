typedef signed short s16;
typedef unsigned char u8;

typedef struct BattlePieceTaskReapplyThenReleaseData {
    s16 index;
    char pad_02[0x4A];
    int value_4C;
    u8 state_50;
} BattlePieceTaskReapplyThenReleaseData;

typedef struct BattlePieceTaskReapplyThenReleaseObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattlePieceTaskReapplyThenReleaseData* data;
} BattlePieceTaskReapplyThenReleaseObject;

typedef struct BattlePieceTaskReapplyThenReleaseSlot {
    int value_00;
    char pad_04[0xC];
} BattlePieceTaskReapplyThenReleaseSlot;

extern BattlePieceTaskReapplyThenReleaseSlot battle_slots[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_interrupt(BattlePieceTaskReapplyThenReleaseObject* object);
extern void battle_slot_pick_idle_state(s16 index, int value);

void battle_piece_task_reapply_then_release(BattlePieceTaskReapplyThenReleaseObject* object) {
    BattlePieceTaskReapplyThenReleaseData* data;
    s16 index;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        data->value_4C = battle_slots[index].value_00;
        battle_slot_pick_idle_state(index, data->value_4C);
        data->state_50 = 0;
        object->state = 1;

    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0) {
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
