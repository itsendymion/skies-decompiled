typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleSlotTaskTwoModeOperationData {
    s16 index;
    char pad_02[0xA];
    s8 field_0C;
    s8 field_0D;
} BattleSlotTaskTwoModeOperationData;

typedef struct BattleSlotTaskTwoModeOperationObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    BattleSlotTaskTwoModeOperationData* data;
} BattleSlotTaskTwoModeOperationObject;

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_interrupt(BattleSlotTaskTwoModeOperationObject* object);
extern void battle_slot_state_reset_to_4(s16 index);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_trace_path(BattleSlotTaskTwoModeOperationData* data, s16 index);
extern void battle_piece_try_move_footprint(BattleSlotTaskTwoModeOperationData* data, int mode, int value, s16 index);

void battle_slot_task_two_mode_operation(BattleSlotTaskTwoModeOperationObject* object) {
    s16 index;
    BattleSlotTaskTwoModeOperationData* data;
    s8 mode;
    s8 value;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            object->state = 1;

            if (data->field_0C == 1) {
                if (data->field_0D == 1) {
                    mode = 1;
                    value = 7;
                } else {
                    mode = 7;
                    value = 7;
                }
            } else if (data->field_0D == 1) {
                mode = 1;
                value = 1;
            } else {
                mode = 7;
                value = 1;
            }

            battle_piece_try_move_footprint(data, mode, value, index);
            battle_slot_state_reset_to_4(index);
            object->state = 1;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 4) != 0) {
            battle_slot_pick_idle_state(index, 0);
            battle_piece_trace_path(data, index);
            battle_piece_task_interrupt(object);
            battle_slot_pick_idle_state(index, 0);
            object->state = 2;
        }
        break;

    case 2:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_task_interrupt(object);
            object->state = 2;
        }
        break;
    }
}
