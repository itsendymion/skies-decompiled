typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80030E5CState {
    u8 id_00;
    u8 pad_01[3];
    u8 index_04;
    u8 pad_05[1];
    s16 value_06;
    s16 value_08;
    u8 pad_0A[0x28];
    s16 state_32;
    u8 pad_34[0x1C];
    u32 flags_50;
    u8 pad_54[0x98];
    u32 flags_EC;
    u32 flags_F0;
    u32 flags_F4;
    u8 pad_F8[0x3C];
    u32 value_134;
} Fn80030E5CState;

typedef struct Fn80030E5CMiddle {
    u8 pad_00[0x4C];
    Fn80030E5CState *state_4C;
} Fn80030E5CMiddle;

typedef struct Fn80030E5CObject {
    u8 pad_00[0x24];
    Fn80030E5CMiddle *middle_24;
} Fn80030E5CObject;

typedef struct Fn80030E5CGlobals {
    u8 pad_00[0x0C];
    s32 value_0C;
    u8 pad_10[0x170];
    s32 value_180;
} Fn80030E5CGlobals;

extern Fn80030E5CGlobals battle_state;

extern void *battle_character_resolve_partner(Fn80030E5CObject *object);
extern s32 battle_actor_state_not_10_17_1d(Fn80030E5CObject *object);
extern s32 battle_characters_on_opposite_sides(u8 index, Fn80030E5CObject *object);
extern s32 battle_slot_status_bits(u8 index, s32 mask);
extern s32 battle_actor_route_state_eligible(Fn80030E5CObject *object);
extern s32 battle_actor_read_action_flags(Fn80030E5CObject *object);
extern void battle_match_dispatch_list_nodes(void *object, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void battle_character_record_history_value(Fn80030E5CState *state);
extern void battle_character_apply_mode_by_id(u8 index, u8 value, s32 mode);
extern void battle_actor_apply_action_event(Fn80030E5CState *state, u8 index);
extern void battle_actor_resolve_queued_actions_second(Fn80030E5CObject *object);

void battle_pair_task_coordinated(Fn80030E5CObject *object)
{
    Fn80030E5CObject *partner;
    Fn80030E5CState *state;
    Fn80030E5CState *partner_state;
    u32 flags;
    s32 initial;
    s32 ready;
    u8 index;

    state = object->middle_24->state_4C;

    switch ((s8)state->state_32) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 24:
    case 25:
    case 26:
    case 0x41:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
        initial = 1;
        break;
    default:
        initial = 0;
        break;
    }
    ready = initial;
    partner = (Fn80030E5CObject *)battle_character_resolve_partner(object);
    index = state->index_04;
    partner_state = partner->middle_24->state_4C;

    if (battle_actor_state_not_10_17_1d(object) == 0) {
        partner_state->flags_F4 &= ~0x20000000u;
    }

    flags = partner_state->flags_F4;
    if (state->state_32 == 0x42) {
        if (battle_characters_on_opposite_sides(partner_state->id_00, object) != 0) {
            ready = 1;
        } else {
            ready = 0;
        }
    }

    if (ready != 0) {
        if (battle_slot_status_bits(state->id_00, 0x200) != 0) {
            ready = 2;
        } else if ((flags & 0x20000000u) != 0) {
            ready = 1;
        } else {
            ready = 0;
        }

        if ((flags & 0x20000000u) != 0 && battle_actor_route_state_eligible(object) != 0) {
            goto first_action;
        }
        if (battle_actor_route_state_eligible(object) == 0 || (s8)ready != 2) {
            goto first_no_action;
        }
first_action:
            if ((s8)ready == 1) {
                battle_match_dispatch_list_nodes(partner, 0x23, -1, battle_state.value_0C,
                             battle_state.value_180);
            } else if ((s8)ready == 2) {
                battle_match_dispatch_list_nodes(object, 0x1E, 0x19, battle_state.value_0C,
                             battle_state.value_180);
            }
            battle_character_record_history_value(partner_state);
            partner_state->value_134 = 1;
            goto first_common;
first_no_action:
        {
            if (battle_actor_read_action_flags(object) != 0) {
                switch ((s8)state->state_32) {
                case 0:
                case 4:
                case 6:
                case 8:
                case 0x11:
                case 0x2C:
                case 0x3E:
                case 0x41:
                case 0x42:
                case 0x44:
                case 0x45:
                case 0x46:
                case 0x47:
                case 0x48:
                case 0x49:
                    ready = 1;
                    break;
                default:
                    ready = 0;
                    break;
                }
                if ((flags & 0x08000000u) != 0) {
                    partner_state->flags_F4 |= 0x00800000u;
                }
                battle_character_apply_mode_by_id(state->index_04, state->id_00,
                            0x18);
                if (ready == 0) {
                    partner_state->flags_EC |= 0x20;
                }
            } else {
                battle_character_apply_mode_by_id(state->index_04, state->id_00,
                            0x18);
            }
        }
first_common:
        battle_actor_apply_action_event(state, index);
        if ((state->flags_50 & 0x40000000u) != 0) {
            state->flags_F0 |= 0x04000000u;
        }
        ;
    } else {
        if (battle_slot_status_bits(state->id_00, 0x200) != 0) {
            ready = 2;
        } else if ((flags & 0x20000000u) != 0) {
            ready = 1;
        } else {
            ready = 0;
        }

        if ((flags & 0x20000000u) != 0 && battle_actor_route_state_eligible(object) != 0) {
            goto second_action;
        }
        if (battle_actor_route_state_eligible(object) == 0 || (s8)ready != 2) {
            goto second_no_action;
        }
second_action:
            if ((s8)ready == 1) {
                battle_match_dispatch_list_nodes(partner, 0x23, -1, battle_state.value_0C,
                             battle_state.value_180);
            } else if ((s8)ready == 2) {
                battle_match_dispatch_list_nodes(object, 0x1E, 0x19, battle_state.value_0C,
                             battle_state.value_180);
            }
            battle_character_record_history_value(partner_state);
            partner_state->value_134 = 1;
            goto second_done;
second_no_action:
        battle_match_dispatch_list_nodes(partner, state->value_06, state->value_08,
                    battle_state.value_0C, battle_state.value_180);
        partner_state->value_134 = 1;
        battle_actor_apply_action_event(state, index);
        battle_actor_resolve_queued_actions_second(partner);
        battle_character_record_history_value(partner_state);
second_done:
        ;
    }
}
