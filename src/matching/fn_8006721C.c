typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RecordEntry {
    char pad_00[8];
    u32 flags_08;
    char pad_0C[0x0C];
} RecordEntry;

typedef struct Record {
    char pad_000[4];
    u8 kind_04;
    char pad_005;
    s16 type_006;
    s16 alternate_008;
    char pad_00A[8];
    s16 state_012;
    char pad_014[6];
    s16 field_01A;
    s16 previous_type_01C;
    char pad_01E[2];
    s16 field_020;
    char pad_022[0x2E];
    u32 flags_050;
    char pad_054[0x88];
    RecordEntry *entries_0DC;
    char pad_0E0[4];
    s16 entry_0E4;
    char pad_0E6[2];
    s16 previous_entry_0E8;
    char pad_0EA[2];
    u32 flags_0EC;
    u32 flags_0F0;
    u32 flags_0F4;
    char pad_0F8[0x3C];
    s32 callback_data_134;
} Record;

typedef struct Outer {
    char pad_00[0x4C];
    Record *record_4C;
} Outer;

typedef struct Source {
    char pad_00[0x24];
    Outer *outer_24;
} Source;

typedef struct GlobalState {
    u32 owner_00;
    s32 state_04;
    char pad_08[0x74];
    u32 flags_7C;
    char pad_80[0x10];
    s16 index_90;
} GlobalState;

extern GlobalState *battle_cut_record;
extern void *battle_debug_root;
extern const char battle_cut_message[];

extern Source *battle_character_find_by_id_or_first(s8 index);
extern s16 battle_character_install_action_callback(Outer *outer, s16 type, s16 alternate, s32 commit);
extern void battle_character_restart_looping_motion(Source *source);
extern s32 battle_actor_state_allows_mode(Source *source);
extern s16 battle_object_mode_from_status_bits(Record *record);
extern s16 battle_slot_capability_code(Record *record);
extern void fn_8025CB24(char *buffer, const char *format, ...);
extern void battle_actor_substitute_action(s16 *type, s16 *alternate, Source *source);

static inline s32 is_special_type(s16 type)
{
    switch (type) {
    case 0x1A:
    case 0x1B:
    case 0x1C:
        return 1;
    default:
        return 0;
    }
}

s32 battle_cut_pick_next_action(Source *source)
{
    s16 next_type;
    s16 alternate = -1;
    Outer * const outer = source->outer_24;
    Record * const current = outer->record_4C;
    Source *target_source;
    Outer *target_outer;
    Record *target;
    s16 result;

    target_source = battle_character_find_by_id_or_first((s8)battle_cut_record->index_90);
    target_outer = target_source->outer_24;
    target = target_outer->record_4C;

    if (current->type_006 == 0xC && target->field_020 == 0x33 &&
        !(battle_cut_record->flags_7C & 0x04000000u)) {
        result = battle_character_install_action_callback(outer, 2, 0, 0);
        battle_cut_record->flags_7C |= 0x04000000u;
        if (result >= 0) {
            current->previous_type_01C = current->type_006;
            current->type_006 = 2;
            current->state_012 = 0;
            current->previous_entry_0E8 = current->entry_0E4;
            current->entry_0E4 = result;
            current->callback_data_134 = 0;
            current->flags_0EC &= 0x7FFFFFFFu;
            battle_character_restart_looping_motion(source);
        }
        return 0;
    }

    if (is_special_type(target->type_006) == 1 &&
        is_special_type(current->type_006) == 0) {
        battle_cut_record->flags_7C &= ~0x04000000u;
    } else {
        s16 current_type;
        s16 target_type;
        GlobalState *transition_state;

        battle_cut_record->flags_7C &= ~0x04000000u;
        if (current->callback_data_134 == 0 ||
            (transition_state = battle_cut_record)->state_04 == 1) {
            goto transition_failed;
        }
        current_type = current->type_006;
        target_type = target->type_006;
        if (current_type == target_type && target->callback_data_134 != 0) {
            goto transition_failed;
        }
        if (current_type == 0xC &&
            (target_type == 0xB || target_type == 0x20)) {
            goto transition_failed;
        }
        if ((transition_state->flags_7C & 0x40000000u) &&
            target_type != 0xE && is_special_type(target_type) != 1) {
            goto transition_failed;
        }
    }
    goto transition_allowed;

transition_failed:
    return 0;

transition_allowed:

    if (current->flags_0EC & 0x40000000u) {
        s32 target_type = target->type_006;

        next_type = (s16)target_type;
        if (target_type < 0x1D) {
            switch (target_type) {
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x18:
            case 0x19:
                goto lower_type_selected;
            }
        } else {
            if (target_type >= 0x1F) {
                goto default_type_selected;
            }
            goto alternate_type_selected;
        }
        goto default_type_selected;

    lower_type_selected:
        next_type = 0x10;
        alternate = -1;
        goto transition_type_selected;

    alternate_type_selected:
        alternate = target->field_01A;
        goto transition_type_selected;

    default_type_selected:
        alternate = -1;
        goto transition_type_selected;
    } else {
        s16 current_type;

        next_type = target->type_006;
        current_type = current->type_006;
        if ((current_type == 0xB || current_type == 0x20) &&
            next_type != current_type) {
            current->flags_0EC &= ~0x20u;
        }

        switch (next_type) {
        case 9:
        case 10:
            next_type = 2;
            break;
        case 4:
        case 5:
            if (battle_actor_state_allows_mode(target_source) == 1) {
                next_type = 2;
            }
            break;
        case 11:
        case 32:
            if (battle_actor_state_allows_mode(target_source) == 1) {
                next_type = 2;
                break;
            }
            if (target->flags_050 & 0x40000000u) {
                next_type = 0xB;
                break;
            }
            result = battle_object_mode_from_status_bits(target);
            switch (result) {
            case 0:
            default:
                switch (target->state_012) {
                case 2:
                case 4:
                case 6:
                    next_type = 2;
                    break;
                default:
                    if (target->flags_0F4 & 0x80000000u) {
                        next_type = 0xC;
                    }
                    break;
                }
                break;
            case 1:
                current->flags_0EC |= 0x20u;
                next_type = 2;
                break;
            case 2:
                next_type = 0xC;
                break;
            }
            break;
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
            next_type = 0x10;
            alternate = -1;
            break;
        case 0x1E:
            alternate = battle_slot_capability_code(target);
            switch (alternate) {
            case 0x23:
            case 0x24:
            case 0x25:
                next_type = 2;
                break;
            }
            break;
        case 0x1D:
            break;
        default:
            alternate = -1;
            break;
        }
    }

transition_type_selected:
    if (current->type_006 == 0xE && next_type != 0xF) {
        char message[0x44];
        fn_8025CB24(message, battle_cut_message);
        return 0;
    }

    if (battle_debug_root == 0) {
        switch (current->type_006) {
        case 0x1A:
        case 0x1B:
        case 0x1C:
            return 0;
        }
    }

    result = battle_character_install_action_callback(outer, next_type, alternate, 1);
    if (result >= 0) {
        battle_actor_substitute_action(&next_type, &alternate, source);
    }

    result = battle_character_install_action_callback(outer, next_type, alternate, 0);
    if (result < 0) {
        switch (next_type) {
        case 5:
        case 8:
            next_type = 4;
            break;
        case 0x13:
            next_type = 6;
            break;
        }
        result = battle_character_install_action_callback(outer, next_type, alternate, 0);
    }

    if (result >= 0) {
        s32 changed = 0;
        s32 mark_target;

        if (current->type_006 != next_type) {
            changed = 1;
        }

        if (current->entries_0DC[result].flags_08 & 0x04000000u) {
            changed = 1;
        }
        if ((current->entries_0DC[result].flags_08 & 0x01000000u) &&
            (current->flags_0EC & 0x00020000u)) {
            changed = 1;
        }

        if (changed) {
            current->kind_04 = target->kind_04;
            current->previous_type_01C = current->type_006;
            current->type_006 = next_type;
            current->alternate_008 = alternate;
            current->state_012 = 0;
            current->previous_entry_0E8 = current->entry_0E4;
            current->entry_0E4 = result;
            if (current->type_006 != 2) {
                current->callback_data_134 = 0;
            }
            switch (current->type_006) {
            case 4:
            case 5:
            case 8:
                mark_target = 1;
                break;
            default:
                mark_target = 0;
                break;
            }
            if (mark_target != 0) {
                target->flags_0EC |= 0x00080000u;
            }
            current->flags_0EC &= ~0x00020000u;
            return 1;
        }
    }

    if (current->flags_0EC & 0x00008000u) {
        current->flags_0EC &= ~0x00008000u;
    }
    return 0;
}
