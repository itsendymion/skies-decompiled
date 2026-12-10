typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8008C98CRecord {
    char pad_00[0xAE];
    s16 flags_AE;
} Fn8008C98CRecord;

typedef struct Fn8008C98CData {
    s16 index;
    char pad_02[6];
    Fn8008C98CRecord *record;
    char pad_0C[0x40];
    int value_4C;
} Fn8008C98CData;

typedef struct Fn8008C98CObject {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    Fn8008C98CData *data;
} Fn8008C98CObject;

typedef struct Fn8008C98CCallbackObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state;
} Fn8008C98CCallbackObject;

extern u8 battle_slots[];
extern Fn8008C98CCallbackObject *battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern int battle_board_pick_first_candidate(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_task_reapply_then_release(void);

void battle_slot_task_two_state_step(Fn8008C98CObject *object)
{
    s16 index;
    Fn8008C98CData *data;
    Fn8008C98CRecord *record;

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
