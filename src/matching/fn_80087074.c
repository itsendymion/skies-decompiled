typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Status {
    s32 state_00;
    s8 value_04;
    char pad_05;
    s16 timer_06;
    char pad_08;
    s8 value_09;
    s8 flag_0A;
    char pad_0B[0x15];
} Status;

typedef struct Work {
    s16 index_00;
    s16 type_02;
    u32 flags_04;
    char pad_08[4];
    s8 mode_0C;
    s8 value_0D;
    char pad_0E[0x29];
    s8 value_37;
    char pad_38[4];
    s32 value_3C;
    char pad_40[0x10];
    u8 state_50;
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
    char pad_05;
    s16 timer_06;
    char pad_08;
    s8 value_09;
    s8 flag_0A;
    char pad_0B[2];
    s8 value_0D;
    char pad_0E[2];
} Runtime;

typedef struct Record {
    char pad_00[0x10];
    s32 flags_10;
    char pad_14[0x10];
    s16 field_24;
} Record;

typedef struct Action {
    char pad_00[0x15];
    s8 enabled_15;
    s8 opcode_16;
    u8 gate_17;
    char pad_18[0xC];
} Action;

extern Status battle_command_records[];
extern Runtime battle_slots[];
extern Object *battle_piece_tasks[];
extern Record *battle_members[];
extern s16 battle_slot_characters[];
extern Action enemy_moves[];
extern s16 battle_turn_wait_bits;

extern int battle_slot_resolve_command_against_target(s32 index, s32 value);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_board_restore_footprint(s32 index);
extern void battle_slot_state_reset_to_4(s16 index);
extern void battle_slot_state_change(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_piece_trace_path(Work *work, s16 index);
extern void battle_piece_try_move_footprint(Work *work, int mode, int value, s16 index);
extern void battle_slot_apply_pending_effect(s16 index, int mode);
extern s8 battle_current_slot_command_resource_byte_discard(void);
extern int battle_resources_ready(Action *action);
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_piece_task_idle_forward_twin(void);

/* Advances an action-driven object through setup, dispatch, and cleanup. */
void battle_action_object_advance(Object *object)
{
    s16 index;
    int value;
    s32 slot;
    Work *work;
    u8 state;

    work = object->work_24;
    index = work->index_00;
    value = battle_command_records[index].value_04;
    state = object->state_19;

    switch (state) {
    case 0:
        if (battle_slot_readiness_filter(index, 22) != 0) {
            battle_slot_pick_idle_state(index, 0);
            if (battle_command_records[index].timer_06 == 0x37 &&
                (work->type_02 == 0x8A || work->type_02 == 0x8B)) {
                object->state_19 = 100;
            } else {
                object->state_19 = 1;
            }
        }
        break;

    case 100: {
        s8 mode;
        s8 handshake_value;

        if (work->mode_0C == 1) {
            if (work->value_0D == 1) {
                mode = 1;
                handshake_value = 7;
            } else {
                mode = 7;
                handshake_value = 7;
            }
        } else if (work->value_0D == 1) {
            mode = 1;
            handshake_value = 1;
        } else {
            mode = 7;
            handshake_value = 1;
        }

        battle_piece_try_move_footprint(work, mode, handshake_value, index);
        battle_slot_state_reset_to_4(index);
        object->state_19 = 101;
        /* fall through */
    }

    case 101:
        if (battle_slot_readiness_filter(index, 4) != 0) {
            battle_slot_pick_idle_state(index, 0);
            battle_piece_trace_path(work, index);
            object->state_19 = 1;
        }
        break;

    case 1:
        slot = index;
        if (battle_slot_readiness_filter(index, 0) != 0) {
            if (battle_slot_resolve_command_against_target(slot, value) != 0) {
                Action *action;
                s16 timer;
                s8 opcode;

            timer = battle_command_records[index].timer_06;

            if (battle_command_records[index].state_00 == 12) {
                action = &enemy_moves[timer + 0x24];
                battle_slot_state_change(index, 11);
            } else {
                action = &enemy_moves[timer];
                battle_slot_state_change(index, 12);
            }

            if (action->enabled_15 != 0) {
                opcode = action->opcode_16;
                battle_members[index]->flags_10 |= 0x4000;

                switch (opcode) {
                case 0:
                case 4:
                case 17:
                    if ((battle_members[index]->flags_10 & 0x10) != 0) {
                        battle_members[index]->flags_10 |= 0x20;
                    } else {
                        battle_members[index]->flags_10 |= 0x10;
                    }
                    break;
                case 31:
                case 32:
                    if ((battle_members[index]->flags_10 & 4) != 0) {
                        battle_members[index]->flags_10 |= 8;
                    } else {
                        battle_members[index]->flags_10 |= 4;
                    }
                    break;
                case 5:
                case 6:
                case 9:
                case 11:
                case 12:
                case 20:
                case 21:
                case 26:
                    if ((battle_members[index]->flags_10 & 0x40) != 0) {
                        battle_members[index]->flags_10 |= 0x80;
                    } else {
                        battle_members[index]->flags_10 |= 0x40;
                    }
                    break;
                default:
                    break;
                }
            } else {
                battle_members[index]->flags_10 |= 0x8000;

                if (battle_current_slot_command_resource_byte_discard() == 0x2B || battle_current_slot_command_resource_byte_discard() == 0x40) {
                    value = battle_command_records[index].value_04;
                    timer = battle_command_records[index].timer_06;
                }

                switch (timer) {
                case 0x2E:
                case 0x41:
                case 0x56:
                    battle_members[index]->field_24 = 1;
                    break;
                case 0x0D:
                case 0x14:
                case 0x25:
                case 0x2F:
                case 0x3F:
                case 0x11E:
                    battle_members[index]->flags_10 |= 0x100;
                    break;
                case 9:
                case 0x37:
                    battle_members[index]->flags_10 |= 0x2000;
                    break;
                case 0x12D:
                    battle_members[index]->flags_10 |= 0x20000;
                    break;
                default:
                    switch (action->opcode_16) {
                    case 0x1F:
                        if ((battle_members[index]->flags_10 & 0x200) != 0) {
                            battle_members[index]->flags_10 |= 0x400;
                        } else {
                            battle_members[index]->flags_10 |= 0x200;
                        }
                        break;
                    case 0x2C:
                        if ((battle_members[index]->flags_10 & 0x800) != 0) {
                            battle_members[index]->flags_10 |= 0x1000;
                        } else {
                            battle_members[index]->flags_10 |= 0x800;
                        }
                        break;
                    case 0x3D:
                    case 0x3E:
                        battle_piece_tasks[index]->work_24->value_37 = 1;
                        /* fall through */
                    case 0x25:
                    case 0x26:
                        battle_slot_apply_pending_effect(index, 0);
                        break;
                    default:
                        break;
                    }
                    break;
                }
            }

                battle_slots[index].value_04 = value;
                battle_slots[index].timer_06 = timer;
                object->state_19 = 11;
            }
        }
        break;

    case 11:
        slot = index;
        if (battle_slot_readiness_filter(index, 11) != 0) {
            s16 timer;
            Action *action;

            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 12;
            timer = battle_command_records[index].timer_06;
            if (battle_command_records[index].state_00 == 12) {
                action = &enemy_moves[timer + 0x24];
            } else {
                action = &enemy_moves[timer];
            }

            switch (action->opcode_16) {
            case 0x3D:
            case 0x3E: {
                    int i;

                    for (i = 4; i < 12; i++) {
                        if (battle_slots[i].value_04 == slot) {
                            battle_slots[i].value_04 = i;
                        }
                        if (battle_slots[i].value_0D == slot) {
                            battle_slots[i].value_0D = i;
                        }
                    }
                    battle_board_restore_footprint(slot);
                    object->flags_18 |= 0x40;
                    battle_piece_tasks[index] = 0;
                    battle_slot_characters[index] = -2;
                    battle_turn_wait_bits &= ~(1 << slot);
                    break;
            }
            default:
                break;
            }
        }
        break;

    case 12:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            s16 timer = battle_command_records[index].timer_06;
            Action *action;

            if (battle_command_records[index].state_00 == 12) {
                action = &enemy_moves[timer + 0x24];
            } else {
                action = &enemy_moves[timer];
            }

            if ((index != value && action->gate_17 != 2) ||
                battle_resources_ready(action) == 1) {
                battle_slot_update_low_value_flag(index);
                battle_slot_pick_idle_state(index, 0);
                object->state_19 = 13;
            }
        }
        break;

    case 13:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            work->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward_twin;
            battle_piece_tasks[index]->state_19 = 0;
            if (battle_current_slot_command_resource_byte_discard() == 0x40) {
                work->flags_04 |= 0x10;
            }
        }
        break;

    default:
        break;
    }
}
