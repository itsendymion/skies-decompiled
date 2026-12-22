typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorMayStartActionState {
    char pad_00[0x06];
    s16 mode_06;
    char pad_08[0x12C];
    s32 state_134;
    char pad_138[0xB8];
    u32 flags_1F0;
} BattleActorMayStartActionState;

typedef struct BattleActorMayStartActionInner {
    char pad_00[0x4C];
    BattleActorMayStartActionState *state_4C;
} BattleActorMayStartActionInner;

typedef struct BattleActorMayStartActionObject {
    char pad_00[0x24];
    BattleActorMayStartActionInner *inner_24;
} BattleActorMayStartActionObject;

typedef struct BattleActorMayStartActionGlobal {
    char pad_00[0x68];
    void *resource_68;
    u32 flags_6C;
} BattleActorMayStartActionGlobal;

extern BattleActorMayStartActionGlobal battle_state;
extern void *battle_debug_root;
extern s32 battle_actor_pending_bit31_done(BattleActorMayStartActionObject *object);

int battle_actor_may_start_action(BattleActorMayStartActionObject *object, s16 mode)
{
    BattleActorMayStartActionState *state = object->inner_24->state_4C;

    if (battle_actor_pending_bit31_done(object) == 0) {
        return 0;
    }

    if (mode == 0x0E && (battle_state.flags_6C & 0x00020000) != 0) {
        return 0;
    }

    if ((state->state_134 == 0 &&
         (*(u32 *)((u8 *)state + 0xEC) & 1) == 0) ||
        (*(u32 *)((u8 *)state + 0xF0) & 0x00080000) != 0) {
        return 0;
    }

    if ((*(u32 *)((u8 *)state + 0xEC) & 0x00000100) != 0) {
        if (mode != 0x0F) {
            return 0;
        }
        if ((battle_state.flags_6C & 0x00000100) != 0) {
            return 0;
        }
        *(u32 *)((u8 *)state + 0xEC) &= ~0x00000100u;
    }

    if (battle_state.resource_68 == 0) {
        goto resource_allowed;
    }
    if (mode == 7) {
        goto resource_allowed;
    }
    if (mode < 7) {
        if (mode == 2) {
            goto resource_allowed;
        }
    }
    goto resource_rejected;

resource_rejected:
    return 0;

resource_allowed:

    if (battle_debug_root == 0) {
        switch (state->mode_06) {
        case 0x1A:
        case 0x1B:
        case 0x1C:
            return 0;
        default:
            break;
        }
    }

    return 1;
}
