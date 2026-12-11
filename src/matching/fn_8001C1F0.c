typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActorStateAllowsModeState {
    s8 index_00;
    char pad_01[5];
    s16 mode_06;
    char pad_08[0x42];
    s16 state_4A;
    char pad_4C[0xA4];
    u32 flags_f0;
} BattleActorStateAllowsModeState;

typedef struct BattleActorStateAllowsModeInner {
    char pad_00[0x4C];
    BattleActorStateAllowsModeState *state_4C;
} BattleActorStateAllowsModeInner;

typedef struct BattleActorStateAllowsModeOuter {
    char pad_00[0x24];
    BattleActorStateAllowsModeInner *inner_24;
} BattleActorStateAllowsModeOuter;

extern int battle_slot_status_bits(s8 index, u32 mask);

int battle_actor_state_allows_mode(BattleActorStateAllowsModeOuter *obj) {
    BattleActorStateAllowsModeState *state = obj->inner_24->state_4C;
    s16 mode = state->mode_06;

    switch (mode) {
    default:
        if ((state->flags_f0 & 0x4u) != 0) {
            if (battle_slot_status_bits(state->index_00, 4) != 0) {
                if (battle_slot_status_bits(state->index_00, 0x800000u) != 0) {
                    return 1;
                }
            }
        }

        return 0;
    case 9:
    case 10:
        if (battle_slot_status_bits(state->index_00, 4) != 0) {
            if (battle_slot_status_bits(state->index_00, 0x800000u) != 0) {
                return 1;
            }
        }

        return 0;
    case 11:
    case 0x20:
        if (battle_slot_status_bits(state->index_00, 4) == 0) {
            goto call_failed;
        }

        if (battle_slot_status_bits(state->index_00, 0x800000u) == 0) {
            goto call_failed;
        }

        switch (state->state_4A) {
        case 4:
        case 5:
        case 8:
            return 1;
        default:
            return 0;
        }

call_failed:
        return 0;
    }
}
