typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Work {
    s16 index_00;
    s16 type_02;
    u32 flags_04;
    char pad_08[0x44];
    s32 saved_mode_4C;
    s8 state_50;
} Work;

typedef struct Object {
    void (*callback)(void);
    char pad_04[0x14];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0xA];
    Work *work_24;
} Object;

typedef struct Record {
    char pad_00[0x1C];
    s32 flags_1C;
} Record;

typedef struct Status {
    char pad_00[0xA];
    u8 byte_0A;
    u8 byte_0B;
    u8 byte_0C;
    char pad_0D[0x13];
} Status;

typedef struct Runtime {
    s32 mode_00;
    s8 value_04;
    char pad_05[4];
    u8 byte_09;
    u8 byte_0A;
    u8 byte_0B;
    u8 byte_0C;
    s8 value_0D;
    char pad_0E[2];
} Runtime;

extern Object *battle_piece_tasks[];
extern Runtime battle_slots[];
extern Status battle_command_records[];
extern Record *battle_members[];
extern s16 battle_slot_characters[];
extern s8 acting_battle_slot;
extern s32 battle_slot_interaction_mode;
extern s32 lbl_80346C24;
extern Object *battle_helper_task;
extern s16 battle_turn_wait_bits;

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_slot_state_change(s16 index, int mode);
extern s8 battle_current_slot_command_resource_byte_discard(void);
extern int battle_resources_ready(void);
extern s32 battle_action_reverses_value(s8 action);
extern int battle_slot_release_untouched(s32 index);
extern int battle_move_targeting_code(s32 index);
extern void battle_board_restore_footprint(s32 index);
extern void battle_piece_task_interrupt(Object *object);
extern void battle_slot_task_state13_then_release(void);

static inline void copy_status(s16 index)
{
    battle_command_records[index].byte_0A = 0;
    battle_command_records[index].byte_0B = index;
    battle_slots[index].byte_0A = battle_command_records[index].byte_0A;
    battle_slots[index].byte_0B = battle_command_records[index].byte_0B;
    battle_slots[index].byte_0C = battle_command_records[index].byte_0C;
}

void battle_slot_task_interaction(Object *object)
{
    s32 slot;
    Work *work;
    s16 index;
    Record *record;
    Record **records;

    records = battle_members;
    work = object->work_24;
    index = work->index_00;
    record = records[index];

    switch (object->state_19) {
    case 0:
        work->saved_mode_4C = battle_slots[index].mode_00;
        work->state_50 = 3;
        object->state_19 = 2;
        break;

    case 2:
        if (work->state_50 == 4 || work->state_50 == 5) {
            int mode;
            s8 result;

            object->state_19 = 3;
            mode = battle_slots[acting_battle_slot].mode_00;
            battle_slot_interaction_mode = mode;

            switch (mode) {
            case 5:
            case 6:
            case 7:
                lbl_80346C24 = 0;
                break;
            case 12:
                result = battle_current_slot_command_resource_byte_discard();
                switch (result) {
                case 5:
                case 6:
                    lbl_80346C24 = 0;
                    break;
                default:
                    lbl_80346C24 = 1;
                    break;
                }
                break;
            case 11:
                result = battle_current_slot_command_resource_byte_discard();
                switch (result) {
                case 5:
                case 6:
                case 44:
                    lbl_80346C24 = 0;
                    break;
                default:
                    lbl_80346C24 = 1;
                    break;
                }
                break;
            case 20:
            case 21:
            default:
                lbl_80346C24 = 1;
                break;
            }
        }
        break;

    case 3:
    {
        s32 target = index;

        if (battle_slot_readiness_filter(index, 22) != 0) {
            if (work->state_50 == 5) {
                battle_piece_tasks[index]->work_24->flags_04 &= 0xFFFFFFDFu;
            } else {
                battle_slot_pick_idle_state(index, work->saved_mode_4C);
            }

            if (lbl_80346C24 != 0 && battle_resources_ready() != 1) {
                break;
            }

            copy_status(index);
            if ((records[index]->flags_1C & 0x2100) != 0) {
                battle_slot_state_change(index, 14);
                object->state_19 = 4;
                switch (work->type_02) {
                case 0x80: case 0x81: case 0x82: case 0x86:
                case 0x88: case 0x89: case 0x8A: case 0x8B:
                case 0x8E: case 0x90: case 0x94: case 0x9A:
                    if (battle_piece_tasks[4] == 0 || battle_piece_tasks[5] == 0) {
                        if (battle_helper_task != 0) {
                            battle_helper_task->state_19 = 0xFF;
                        }
                    }
                    break;
                }
            } else {
                object->state_19 = 10;
            }
            break;
        }

        if (battle_action_reverses_value(battle_current_slot_command_resource_byte_discard()) == 0 || work->state_50 == 5) {
            if (battle_slot_release_untouched(target) != 0) {
                work->flags_04 &= 0xFFFFFFDFu;
            }
            break;
        }

        {
            int result = (u8)battle_move_targeting_code(acting_battle_slot);

            if (result < 200 &&
                battle_slots[acting_battle_slot].value_04 == target &&
                (records[index]->flags_1C & 8) == 0) {
                break;
            }
            if (result <= 6 || battle_slot_release_untouched(target) == 0) {
                break;
            }
        }

        battle_slot_pick_idle_state(index, work->saved_mode_4C);
        battle_slots[index].byte_09 = 1;
        copy_status(index);
        if ((records[index]->flags_1C & 0x2100) != 0) {
            battle_slot_state_change(index, 14);
            object->state_19 = 4;
            switch (work->type_02) {
            case 0x80: case 0x81: case 0x82: case 0x86:
            case 0x88: case 0x89: case 0x8A: case 0x8B:
            case 0x8E: case 0x90: case 0x94: case 0x9A:
                if (battle_piece_tasks[4] == 0 || battle_piece_tasks[5] == 0) {
                    if (battle_helper_task != 0) {
                        battle_helper_task->state_19 = 0xFF;
                    }
                }
                break;
            }
        } else {
            object->state_19 = 10;
        }
        break;
    }

    case 4:
        slot = index;
        if (battle_slot_readiness_filter(index, 14) != 0) {
            int i;

            record->flags_1C &= 8;
            record->flags_1C |= 0x100;
            for (i = 4; i <= 11; i++) {
                if (battle_slots[i].value_04 == slot) {
                    battle_slots[i].value_04 = i;
                }
                if (battle_slots[i].value_0D == slot) {
                    battle_slots[i].value_0D = i;
                }
            }

            if (index >= 4) {
                battle_board_restore_footprint(slot);
                object->flags_18 |= 0x40;
                battle_piece_tasks[index] = 0;
            } else {
                battle_piece_tasks[index]->callback = battle_slot_task_state13_then_release;
                battle_piece_tasks[index]->state_19 = 0;
            }
            battle_slot_characters[index] = -2;
            battle_turn_wait_bits &= ~(1 << slot);
        }
        break;

    case 10:
        if (battle_resources_ready() == 1 && battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_task_interrupt(object);
        }
        break;
    }
}
