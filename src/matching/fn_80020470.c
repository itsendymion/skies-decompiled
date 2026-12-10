typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80020470State {
    char pad_00[0x06];
    s16 mode_06;
    char pad_08[0x12C];
    s32 state_134;
    char pad_138[0xB8];
    u32 flags_1F0;
} Fn80020470State;

typedef struct Fn80020470Inner {
    char pad_00[0x4C];
    Fn80020470State *state_4C;
} Fn80020470Inner;

typedef struct Fn80020470Object {
    char pad_00[0x24];
    Fn80020470Inner *inner_24;
} Fn80020470Object;

typedef struct Fn80020470Global {
    char pad_00[0x68];
    void *resource_68;
    u32 flags_6C;
} Fn80020470Global;

extern Fn80020470Global battle_state;
extern void *lbl_80347394;
extern s32 battle_actor_pending_bit31_done(Fn80020470Object *object);

int battle_actor_may_start_action(Fn80020470Object *object, s16 mode)
{
    Fn80020470State *state = object->inner_24->state_4C;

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

    if (lbl_80347394 == 0) {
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
