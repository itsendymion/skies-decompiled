typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8002ECA4State {
    s8 index;
    char pad_01[0x33];
    s16 event;
    s32 value_38;
    s16 slots[3];
    char pad_42[0x0E];
    u32 flags_50;
    char pad_54[0x98];
    u32 flags_EC;
    u32 flags_F0;
    u32 flags_F4;
    char pad_F8[0xE4];
    void *action_data;
} Fn8002ECA4State;

typedef struct Fn8002ECA4Input {
    s8 index;
    char pad_01[5];
    s16 mode;
    char pad_08[0x2A];
    s16 event;
} Fn8002ECA4Input;

typedef struct Fn8002ECA4Middle {
    char pad_00[0x44];
    s16 slot_44;
    s16 slot_46;
    s16 slot_48;
    char pad_4A[2];
    Fn8002ECA4State *state_4C;
} Fn8002ECA4Middle;

typedef struct Fn8002ECA4Actor {
    char pad_00[0x24];
    Fn8002ECA4Middle *middle_24;
} Fn8002ECA4Actor;

typedef struct Fn8002ECA4Profile {
    char pad_00[0x14];
    s32 value_14;
} Fn8002ECA4Profile;

typedef struct Fn8002ECA4Mode {
    char pad_00[8];
    s8 mode;
    char pad_09[1];
    s8 flags;
    char pad_0B[5];
} Fn8002ECA4Mode;

extern Fn8002ECA4Actor *battle_piece_tasks[];
extern Fn8002ECA4Profile *battle_members[];
extern Fn8002ECA4Mode battle_slots[];

extern Fn8002ECA4Actor *battle_character_find_by_id_or_first(s32 index);
extern void battle_slot_apply_pending_effect(s8 index, s8 action);
extern s32 battle_slot_payload_pointer(s32 index);

void battle_actor_apply_action_event(Fn8002ECA4Input *input, s32 index) {
    Fn8002ECA4Actor *actor;
    Fn8002ECA4State *state;
    s32 profile_value;
    s32 busy;
    s8 mode;
    s8 i;

    actor = battle_character_find_by_id_or_first(index);
    state = actor->middle_24->state_4C;

    if (battle_piece_tasks[(s8)index] == 0) {
        return;
    }
    if (state->action_data == 0) {
        return;
    }

    profile_value = battle_members[(s8)state->index]->value_14;
    battle_slot_apply_pending_effect((s8)index, 1);
    state->flags_F0 |= 0x08000000u;
    state->value_38 = battle_slot_payload_pointer((s8)index);
    state->slots[0] = battle_piece_tasks[(s8)index]->middle_24->slot_44;
    state->slots[1] = battle_piece_tasks[(s8)index]->middle_24->slot_46;
    state->slots[2] = battle_piece_tasks[(s8)index]->middle_24->slot_48;
    state->event = input->event;

    switch (input->mode) {
    case 0x18:
        state->flags_F0 |= 0x00000100;
        break;
    default:
        state->flags_F0 &= ~0x00000100u;
        break;
    }

    state->flags_50 &= 0x0FFFFFFFu;
    if ((s8)index == input->index) {
        return;
    }

    mode = battle_slots[(s8)index].mode;
    switch (mode) {
    case 0:
        state->flags_50 |= 0x80000000u;
        break;
    case 5:
        busy = 0;
        if (profile_value > state->value_38) {
            for (i = 0; i < 3; i++) {
                if (state->slots[i] == 5 || state->slots[i] == 6 || state->slots[i] == 0x44) {
                    busy = 1;
                    break;
                }
            }
        } else {
            if (profile_value == 0) {
                busy = 0;
            } else {
                busy = 1;
            }
        }
        if (busy != 0) {
            state->flags_50 |= 0x40000000u;
        }
        break;
    }

    if (battle_slots[(s8)index].flags != 0) {
        state->flags_50 |= 0x20000000u;
    }
}
