typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleSlotTaskTwoStateStepRecord {
    char pad_00[0xAE];
    s16 flags_AE;
} BattleSlotTaskTwoStateStepRecord;

typedef struct BattleSlotTaskTwoStateStepData {
    s16 index;
    char pad_02[6];
    BattleSlotTaskTwoStateStepRecord *record;
    char pad_0C[0x40];
    int value_4C;
} BattleSlotTaskTwoStateStepData;

typedef struct BattleSlotTaskTwoStateStepObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattleSlotTaskTwoStateStepData *data;
} BattleSlotTaskTwoStateStepObject;

typedef struct BattleSlotTaskTwoStateStepCallbackObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state;
} BattleSlotTaskTwoStateStepCallbackObject;

extern u8 battle_slots[];
extern BattleSlotTaskTwoStateStepCallbackObject *battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern int battle_board_pick_first_candidate(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_task_reapply_then_release(void);

void battle_slot_task_two_state_step(BattleSlotTaskTwoStateStepObject *object)
{
    s16 index;
    BattleSlotTaskTwoStateStepData *data;
    BattleSlotTaskTwoStateStepRecord *record;

    data = object->data;
    record = data->record;
    index = data->index;

    switch (object->state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) == 0) {
            break;
        }

        if ((record->flags_AE & 0x400) == 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state = 1;
        } else {
            signed char value;

            data->value_4C = 2;
            value = battle_board_pick_first_candidate(index, index < 4 ? 2 : 1);
            battle_slots[index * 16 + 0xD] = value;
            object->state = 1;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_tasks[index]->callback = battle_piece_task_reapply_then_release;
            battle_piece_tasks[index]->state = 0;
        }
        break;
    }
}
