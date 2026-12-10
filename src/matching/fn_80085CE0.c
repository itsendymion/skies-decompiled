typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Status {
    s32 state_00;
    s8 value_04;
    char pad_05[4];
    s8 value_09;
    s8 flag_0A;
    char pad_0B[0x15];
} Status;

typedef struct Work {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
    char pad_08[0x34];
    s32 value_3C;
    char pad_40[0x10];
    u8 state_50;
} Work;

typedef struct Object {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0xA];
    Work *work_24;
} Object;

typedef struct Runtime {
    char pad_00[4];
    s8 value_04;
    char pad_05[4];
    s8 value_09;
    s8 flag_0A;
    char pad_0B[2];
    s8 value_0D;
    char pad_0E[2];
} Runtime;

typedef struct Record {
    char pad_00[0x1C];
    u32 flags_1C;
} Record;

extern Status battle_command_records[];
extern Runtime battle_slots[];
extern Object *battle_piece_tasks[];
extern Record *battle_members[];
extern s16 battle_slot_characters[];
extern s32 lbl_80347348;
extern s16 battle_turn_wait_bits;

extern int battle_slot_resolve_command_against_target(s16 index, s8 value);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_state_change(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_action_dispatch(s16 source, s8 target, int mode, s8 value);
extern void battle_effect_apply_to_slot(s16 index, s16 mode, s16 value);
extern void battle_piece_task_idle_forward(void);
extern void battle_slot_task_state13_then_release(void);

static inline s8 map_value(s8 value)
{
    switch (value) {
    case 0x46:
        return 11;
    case 0x45:
        return 9;
    case 0x47:
        return 12;
    case 0x48:
        return 14;
    case 0x49:
        return 26;
    case 4:
        return 3;
    case 8:
        return 7;
    default:
        return value;
    }
}

void battle_slot_task_targeted_interaction(Object *object)
{
    s16 index;
    int value;
    Work *work;
    u8 state;

    work = object->work_24;
    index = work->index_00;
    value = battle_command_records[index].value_04;
    state = object->state_19;

    switch (state) {
    case 0:
        if (value == -1) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 20;
        } else {
            object->state_19 = 1;
        }
        break;

    case 1:
        if (battle_slot_resolve_command_against_target(index, value) != 0) {
            s8 target_value = battle_command_records[value].value_09;

            if (target_value != -1) {
                s16 previous;

                target_value = map_value(target_value);
                previous = battle_piece_tasks[value]->work_24->value_3C;
                battle_action_dispatch(index, value, 0, target_value);
                battle_piece_tasks[value]->work_24->value_3C = previous;
            }
            object->state_19 = 100;
        } else {
            break;
        }
        /* fall through */

    case 100:
        battle_slot_state_change(index, 7);
        battle_slots[index].value_04 = value;
        battle_piece_tasks[value]->work_24->flags_04 |= 0x20;
        battle_piece_tasks[value]->work_24->state_50 = 4;
        battle_slots[value].value_09 = 0;
        object->state_19 = 11;
        break;

    case 11:
        if (battle_slot_readiness_filter(index, 7) != 0) {
            s8 target_value;

            lbl_80347348 = 1;
            target_value = battle_command_records[value].value_09;
            if (target_value != -1) {
                switch (target_value) {
                case 0x46:
                    target_value = 11;
                    break;
                case 0x45:
                    target_value = 9;
                    break;
                case 0x47:
                    target_value = 12;
                    break;
                case 0x48:
                    target_value = 14;
                    break;
                case 0x49:
                    target_value = 26;
                    break;
                case 4:
                    target_value = 3;
                    break;
                case 8:
                    target_value = 7;
                    break;
                }
                battle_effect_apply_to_slot(value, 0, target_value);
            }

            if (battle_command_records[value].flag_0A != 0) {
                battle_piece_tasks[value]->work_24->state_50 = 4;
                battle_slots[index].value_09 = 0;
                object->state_19 = 14;
            } else {
                object->state_19 = 15;
                battle_slot_pick_idle_state(index, 0);
            }
        }
        break;

    case 14:
        if (battle_slot_readiness_filter(index, 18) != 0) {
            battle_command_records[value].flag_0A = 0;
            battle_slots[value].flag_0A = 0;
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 15;
        }
        break;

    case 15:
        if (battle_slot_readiness_filter(index, 22) != 0 &&
            battle_slot_readiness_filter(value, 22) != 0) {
            if ((battle_members[index]->flags_1C & 0x2100) != 0) {
                battle_slot_state_change(index, 14);
                battle_slot_characters[index] = -2;
                object->state_19 = 17;
            } else {
                battle_slot_pick_idle_state(index, 0);
                object->state_19 = 16;
            }
        }
        break;

    case 16:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            work->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;

    case 17:
        if (battle_slot_readiness_filter(index, 14) != 0) {
            int i;

            work->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_slot_task_state13_then_release;
            battle_piece_tasks[index]->state_19 = 0;
            for (i = 4; i < 12; i++) {
                if (battle_slots[i].value_04 == index) {
                    battle_slots[i].value_04 = i;
                }
                if (battle_slots[i].value_0D == index) {
                    battle_slots[i].value_0D = i;
                }
            }
            battle_turn_wait_bits &= ~(1 << index);
        }
        break;

    case 20:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
            work->flags_04 |= 2;
        }
        break;

    default:
        break;
    }
}
