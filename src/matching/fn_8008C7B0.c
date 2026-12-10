typedef signed short s16;
typedef signed char s8;
typedef unsigned char u8;

typedef struct Fn8008C7B0Data {
    s16 index;
    char pad_02[0x15];
    u8 field_17;
    u8 field_18;
} Fn8008C7B0Data;

typedef struct Fn8008C7B0Object {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0xA];
    Fn8008C7B0Data* data;
} Fn8008C7B0Object;

typedef struct Fn8008C7B0CallbackObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state;
} Fn8008C7B0CallbackObject;

extern Fn8008C7B0CallbackObject* battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern int battle_piece_task_interrupt(Fn8008C7B0Object* object);
extern void battle_piece_step_away_from_target(Fn8008C7B0Data* data, int mode);
extern void battle_slot_state_set_and_restart(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_trace_path(Fn8008C7B0Data* data, s16 index);
extern void battle_piece_try_move_footprint(Fn8008C7B0Data* data, int mode, int value, s16 index);
extern void battle_piece_task_wait_and_rebuild(void);

void battle_piece_task_two_stage(Fn8008C7B0Object* object) {
    Fn8008C7B0Data* data;
    s16 index;

    data = object->data;
    index = data->index;

    switch (object->state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) == 0) {
            break;
        }

        data = object->data;
        if (index < 4) {
            battle_piece_step_away_from_target(data, 2);
        } else {
            battle_piece_step_away_from_target(data, 1);
        }

        if ((s8)data->field_17 != 0) {
            battle_piece_try_move_footprint(data, data->field_17, data->field_18, index);
            battle_slot_state_set_and_restart(index, 0xF);
            object->state = 1;
        } else {
            battle_slot_pick_idle_state(index, 0);
            battle_piece_tasks[index]->callback = (void (*)(void))battle_piece_task_wait_and_rebuild;
            battle_piece_tasks[index]->state = 0;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0xF) == 0) {
            break;
        }

        battle_piece_trace_path(data, index);
        object->state = 0;
        if (battle_piece_task_interrupt(object) != 0) {
            battle_slot_pick_idle_state(index, 0);
            break;
        }

        data = object->data;
        if (index < 4) {
            battle_piece_step_away_from_target(data, 2);
        } else {
            battle_piece_step_away_from_target(data, 1);
        }

        if ((s8)data->field_17 != 0) {
            battle_piece_try_move_footprint(data, data->field_17, data->field_18, index);
            battle_slot_state_set_and_restart(index, 0xF);
            object->state = 1;
        } else {
            battle_slot_pick_idle_state(index, 0);
            battle_piece_tasks[index]->callback = (void (*)(void))battle_piece_task_wait_and_rebuild;
            battle_piece_tasks[index]->state = 0;
        }
        break;
    }
}
