typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Status {
    s32 state_00;
    s8 value_04;
    char pad_05[3];
    s8 mode_08;
    s8 value_09;
    s8 flag_0A;
    char pad_0B[0x15];
} Status;

typedef struct Work {
    s16 index_00;
    s16 kind_02;
    u32 flags_04;
    char pad_08[4];
    s8 choice_0C;
    s8 choice_0D;
    char pad_0E[6];
    s8 count_14;
    s8 cursor_15;
    char pad_16;
    u8 first_pair_17[2];
    char pad_19[0x23];
    s32 value_3C;
    char pad_40[0x10];
    u8 state_50;
    u8 pad_51[2];
    u8 grid_53[0x79];
    s16 timeout_CC;
} Work;

typedef struct Object {
    void (*callback)(void);
    char pad_04[0x14];
    u8 flags_18;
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

typedef struct SavedPartnerValue {
    s16 value;
} SavedPartnerValue;

extern Status battle_command_records[];
extern Runtime battle_slots[];
extern Object *battle_piece_tasks[];
extern Record *battle_members[];
extern s16 battle_slot_characters[];
extern s32 lbl_80347348;
extern s16 battle_turn_wait_bits;

extern int battle_slot_resolve_command_against_target(s32 index, s32 value);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_path_skip_straight_run(Work *work);
extern void battle_slot_state_reset_to_4(s16 index);
extern void battle_slot_state_change(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_trace_path(Work *work, s16 index);
extern s32 battle_piece_try_move_footprint(Work *work, u8 first, u8 second, s16 index);
extern s32 battle_piece_path_walk_and_mark(Work *work);
extern s32 battle_action_dispatch(s16 source, s8 target, int mode, s8 value);
extern void battle_effect_apply_to_slot(s16 index, s16 mode, s16 value);
extern void battle_piece_task_idle_forward_twin(void);
extern s32 battle_board_formation_fits(u8 first, u8 second, u8 *grid, unsigned int index);
extern void battle_board_restore_footprint(s32 index);
extern s32 battle_piece_move_target;
extern s16 battle_step_wait_bits;
extern void battle_slot_task_state13_then_release(void);

static inline s8 map_value(s8 value)
{
    switch (value) {
    case 0x46: return 11;
    case 0x45: return 9;
    case 0x47: return 12;
    case 0x48: return 14;
    case 0x49: return 26;
    case 4: return 3;
    case 8: return 7;
    default: return value;
    }
}

void battle_piece_task_move(Object *object)
{
    s16 index;
    s32 value;
    s32 source;
    Work *work;
    u8 second;
    s16 previous;
    u8 first;

    work = object->work_24;
    index = work->index_00;
    value = battle_command_records[index].value_04;
    switch (object->state_19) {
    case 0:
        battle_piece_move_target = -1;
        battle_slots[index].value_04 = value;
        if (value == -1) {
            battle_slot_pick_idle_state(index, 0);
            battle_step_wait_bits |= 0x2000;
            work->timeout_CC = 60;
            object->state_19 = 21;
            break;
        }
        if (work->kind_02 == 0x8A || work->kind_02 == 0x8B) {
            object->state_19 = 200;
            break;
        }
        object->state_19 = 1;
        work->cursor_15 = 0;
        if ((s8)battle_piece_path_walk_and_mark(work) == 0) {
            object->state_19 = 10;
            break;
        }
        /* fall through */
    case 1:
        battle_piece_path_skip_straight_run(work);
        first = ((u8 *)work)[0x17 + work->cursor_15 * 2];
        second = ((u8 *)work)[0x18 + work->cursor_15 * 2];
        if (battle_board_formation_fits(first, second, work->grid_53, index) == 0) {
            battle_slot_pick_idle_state(index, 0);
            battle_step_wait_bits |= 0x2000;
            work->timeout_CC = 60;
            object->state_19 = 21;
            break;
        }
        battle_piece_try_move_footprint(work, first, second, index);
        battle_slot_state_reset_to_4(index);
        object->state_19 = 2;
        break;
    case 2:
        source = index;
        if (battle_slot_readiness_filter(index, 4) != 0) {
            battle_piece_trace_path(work, index);
            work->cursor_15++;
            if (work->cursor_15 == work->count_14) {
                if (battle_slot_resolve_command_against_target(source, value) != 0) {
                    s8 target_value;
                    target_value = (s8)battle_command_records[value].value_09;
                    battle_piece_move_target = target_value;
                    if (target_value != -1) {
                        target_value = map_value(target_value);
                        previous = battle_piece_tasks[value]->work_24->value_3C;
                        battle_action_dispatch(index, value, 0, target_value);
                        battle_piece_tasks[value]->work_24->value_3C = previous;
                    }
                    if (battle_command_records[value].mode_08 == 2) battle_slot_state_change(index, 6);
                    else battle_slot_state_change(index, 5);
                    battle_piece_tasks[value]->work_24->flags_04 |= 0x20;
                    battle_slots[value].value_09 = 0;
                    battle_piece_tasks[value]->work_24->state_50 = 4;
                    object->state_19 = 11;
                } else object->state_19 = 10;
            } else {
                battle_piece_path_skip_straight_run(work);
                first = ((u8 *)work)[0x17 + work->cursor_15 * 2];
                second = ((u8 *)work)[0x18 + work->cursor_15 * 2];
                if (battle_board_formation_fits(first, second, work->grid_53, source) == 0) {
                    battle_slot_pick_idle_state(index, 0);
                    battle_step_wait_bits |= 0x2000;
                    work->timeout_CC = 60;
                    object->state_19 = 21;
                    break;
                }
                battle_piece_try_move_footprint(work, first, second, index);
                battle_slot_state_reset_to_4(index);
            }
        }
        break;
    case 200:
        if (work->choice_0C == 1) {
            if (work->choice_0D == 1) { first = 1; second = 7; }
            else { first = 7; second = 7; }
        } else {
            if (work->choice_0D == 1) { first = 1; second = 1; }
            else { first = 7; second = 1; }
        }
        battle_piece_try_move_footprint(work, first, second, index);
        battle_slot_state_reset_to_4(index);
        object->state_19 = 201;
        break;
    case 201:
        if (battle_slot_readiness_filter(index, 4) != 0) {
            battle_slot_pick_idle_state(index, 0);
            battle_piece_trace_path(work, index);
            object->state_19 = 202;
        }
        break;
    case 202:
        if (battle_slot_readiness_filter(index, 0) != 0) object->state_19 = 10;
        break;
    case 10:
        if (battle_slot_resolve_command_against_target(index, value) == 0) break;
        {
            s8 target_value;
            target_value = (s8)battle_command_records[value].value_09;
            battle_piece_move_target = target_value;
            if (target_value != -1) {
                switch (target_value) {
                case 0x46: target_value = 11; break;
                case 0x45: target_value = 9; break;
                case 0x47: target_value = 12; break;
                case 0x48: target_value = 14; break;
                case 0x49: target_value = 26; break;
                case 4: target_value = 3; break;
                case 8: target_value = 7; break;
                }
                previous = battle_piece_tasks[value]->work_24->value_3C;
                battle_action_dispatch(index, value, 0, target_value);
                battle_piece_tasks[value]->work_24->value_3C = previous;
            }
        }
        object->state_19 = 100;
        /* fall through */
    case 100:
        if (battle_command_records[value].mode_08 == 2) battle_slot_state_change(index, 6);
        else battle_slot_state_change(index, 5);
        battle_slots[index].value_04 = value;
        battle_piece_tasks[value]->work_24->flags_04 |= 0x20;
        battle_slots[value].value_09 = 0;
        battle_piece_tasks[value]->work_24->state_50 = 4;
        object->state_19 = 11;
        break;
    case 11:
        if (battle_slot_readiness_filter(index, 5) != 0) {
            lbl_80347348 = 1;
            if (battle_command_records[value].flag_0A != 0) {
                object->state_19 = 14;
                battle_slots[index].value_09 = 0;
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
            break;
        }
        /* fall through */
    case 15:
        if (battle_slot_readiness_filter(index, 22) == 0 || battle_slot_readiness_filter(value, 22) == 0) break;
        if ((battle_members[index]->flags_1C & 0x2100) != 0) {
            battle_slot_state_change(index, 14);
            battle_slot_characters[index] = -2;
            object->state_19 = 17;
        } else {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 16;
        }
        {
            s8 target_value;
            target_value = battle_command_records[value].value_09;
            if (battle_piece_move_target != target_value) { for (;;) {} }
            if (target_value != -1) {
                target_value = map_value(target_value);
                if (battle_piece_move_target == -1) { for (;;) {} }
                battle_effect_apply_to_slot(value, 0, target_value);
            }
        }
        break;
    case 16:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            work->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward_twin;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;
    case 17:
        source = index;
        if (battle_slot_readiness_filter(index, 14) != 0) {
            s32 i;
            for (i = 4; i < 12; i++) {
                if (battle_slots[i].value_04 == source) battle_slots[i].value_04 = i;
                if (battle_slots[i].value_0D == source) battle_slots[i].value_0D = i;
            }
            battle_board_restore_footprint(source);
            object->flags_18 |= 0x40;
            battle_piece_tasks[index] = 0;
            battle_slot_characters[index] = -2;
            battle_turn_wait_bits &= ~(1 << source);
        }
        break;
    case 20:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward_twin;
            battle_piece_tasks[index]->state_19 = 0;
            work->flags_04 |= 2;
        }
        break;
    case 21:
        if (battle_slot_readiness_filter(index, 0) != 0) object->state_19 = 22;
        break;
    case 22:
        if (work->timeout_CC-- <= 0) {
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward_twin;
            battle_piece_tasks[index]->state_19 = 0;
            work->flags_04 |= 2;
            battle_step_wait_bits &= ~0x2000;
        }
        break;
    }
}
