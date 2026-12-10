typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8008B9E0Record {
    char pad_00[0x1C];
    u32 flags;
    char pad_20[0x8E];
    s16 field_AE;
} Fn8008B9E0Record;

typedef struct Fn8008B9E0Data {
    s16 index;
    char pad_02[2];
    u32 flags;
    Fn8008B9E0Record* record;
    char pad_0C[8];
    s8 field_14;
} Fn8008B9E0Data;

typedef struct Fn8008B9E0Object Fn8008B9E0Object;

struct Fn8008B9E0Object {
    void (*callback)(Fn8008B9E0Object*);
    char pad_04[0x15];
    u8 state;
    char pad_1A[0xA];
    Fn8008B9E0Data* data;
};

typedef struct Fn8008B9E0State {
    int state;
    s8 value;
    char pad_05;
    s16 timer;
    char pad_08[0x18];
} Fn8008B9E0State;

extern Fn8008B9E0State battle_command_records[];
extern Fn8008B9E0Object* battle_piece_tasks[];

extern int battle_slot_is_able(s8 index);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern int battle_enemy_slot_choose_target(s16 index);
extern void battle_enemy_slot_target_for_command(s16 index);
extern int battle_piece_moves_twice(s16 index);
extern int battle_piece_touches(s16 index, int value);
extern int game_rand(void);

extern void battle_action_object_advance(Fn8008B9E0Object* object);
extern void battle_slot_task_paired_interaction(Fn8008B9E0Object* object);
extern void battle_piece_task_move(Fn8008B9E0Object* object);
extern void battle_command_guard_twin(Fn8008B9E0Object* object);
extern void battle_slot_task_flee(Fn8008B9E0Object* object);

/* Task callback for slots 4..11 (battle_phase_start_acting_slot): waits for the slot to become
   ready, then picks the action handler from battle_command_records[index] (command
   word, s8 target, s16 sub-value) and installs it on battle_piece_tasks[index]. */
void battle_slot_task_choose_action(Fn8008B9E0Object* object) {
    s16 index;
    Fn8008B9E0Data* data;
    Fn8008B9E0Record* record;
    int state;

    data = object->data;
    record = data->record;
    index = data->index;

    switch (object->state) {
    case 0:
        /* Record flags 0x6500: do not act; report through data flag 2. */
        if (record->flags & 0x6500) {
            data->flags |= 2;
            break;
        }

        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state = 10;
        }
        break;

    case 10:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            object->state = 20;
        }
        break;

    case 20:
        /* Record flag 0x800 forces command 3 with a freshly selected target. */
        if (record->flags & 0x800) {
            battle_command_records[index].state = 3;
            battle_command_records[index].timer = 0;
            if (battle_enemy_slot_choose_target(index) == 0) {
                battle_command_records[index].timer = 1;
            }
            state = 3;
        } else {
            state = battle_command_records[index].state;
        }

        /* Sub-values 0x3B/0x36 (and command 12 with 0x118/0x11B below) fall
           back when companion slots 4..6 are inactive. */
        if ((battle_command_records[index].timer == 0x3B ||
             battle_command_records[index].timer == 0x36) &&
            (battle_slot_is_able(4) == 0 || battle_slot_is_able(5) == 0)) {
            battle_command_records[index].state = 3;
            battle_command_records[index].timer = 0;
            if (battle_enemy_slot_choose_target(index) == 0) {
                battle_command_records[index].timer = 1;
            }
            state = 3;
        }

        if (battle_command_records[index].state == 12 &&
            battle_command_records[index].timer == 0x118 &&
            (battle_slot_is_able(4) == 0 || battle_slot_is_able(5) == 0 ||
             battle_slot_is_able(6) == 0)) {
            battle_command_records[index].state = 3;
            battle_command_records[index].timer = 0;
            if (battle_enemy_slot_choose_target(index) == 0) {
                battle_command_records[index].timer = 1;
            }
            state = 3;
        }

        if (battle_command_records[index].state == 12 &&
            battle_command_records[index].timer == 0x11B &&
            (battle_slot_is_able(4) == 0 || battle_slot_is_able(5) == 0)) {
            battle_command_records[index].state = 1;
            battle_command_records[index].timer = 5;
            state = 1;
        }

        switch (state) {
        case 3:
            if ((record->field_AE & 0x20) == 0 ||
                (record->field_AE & 0x80) == 0) {
                if (record->field_AE & 0x80) {
                    if (game_rand() % 10 > 3 &&
                        (record->field_AE & 0x40)) {
                        battle_command_records[index].timer = 0;
                        if (battle_enemy_slot_choose_target(index) == 0) {
                            battle_command_records[index].timer = 1;
                        } else if (battle_piece_moves_twice(index) == 0 &&
                                   battle_piece_tasks[index]->data->field_14 <= 4) {
                            goto select_callback;
                        }
                    }
                } else {
                    battle_command_records[index].timer = 0;
                    if (battle_enemy_slot_choose_target(index) == 0) {
                        battle_command_records[index].timer = 1;
                    } else {
                        goto select_callback;
                    }
                }
            }

            /* Refresh the target, then test contact with it (battle_piece_touches). */
            battle_enemy_slot_target_for_command(index);
            if (battle_piece_touches(index, battle_command_records[index].value) != 0) {
                if (record->field_AE & 0x40) {
                    battle_command_records[index].timer = 0;
                    if (battle_enemy_slot_choose_target(index) == 0) {
                        battle_command_records[index].timer = 1;
                    }
                }
            } else {
                battle_command_records[index].timer = 1;
            }

        /* Sub-value 0 installs and runs battle_piece_task_move now; otherwise battle_slot_task_paired_interaction. */
        select_callback:
            if (battle_command_records[index].timer == 0) {
                battle_piece_tasks[index]->callback = battle_piece_task_move;
                battle_piece_tasks[index]->state = 0;
                battle_piece_task_move(object);
            } else {
                battle_piece_tasks[index]->callback = battle_slot_task_paired_interaction;
                battle_piece_tasks[index]->state = 0;
            }
            break;

        case 4:
            battle_piece_tasks[index]->callback = battle_command_guard_twin;
            battle_piece_tasks[index]->state = 0;
            break;

        case 6:
            battle_piece_tasks[index]->callback = battle_slot_task_flee;
            battle_piece_tasks[index]->state = 0;
            break;

        case 1:
        case 12:
            battle_enemy_slot_target_for_command(index);
            battle_piece_tasks[index]->callback = battle_action_object_advance;
            battle_piece_tasks[index]->state = 0;
            break;
        }

        data->flags |= 1;
        break;
    }
}
