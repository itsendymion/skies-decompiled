typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActorResolveModeChangeState {
    char pad_00[0x4];
    u8 field_04;
    char pad_05[0x1];
    s16 field_06;
    s16 field_08;
    char pad_0A[0x8];
    s16 field_12;
    char pad_14[0x4];
    s16 field_18;
    s16 field_1A;
    s16 field_1C;
    char pad_1E[0xC6];
    s16 field_E4;
    char pad_E6[0x2];
    s16 field_E8;
    char pad_EA[0x2];
    u32 flags_EC;
    char pad_F0[0x44];
    s32 field_134;
} BattleActorResolveModeChangeState;

typedef struct BattleActorResolveModeChangeOwner {
    char pad_00[0x4C];
    BattleActorResolveModeChangeState *state_4C;
} BattleActorResolveModeChangeOwner;

typedef struct BattleActorResolveModeChangeObject {
    char pad_00[0x24];
    BattleActorResolveModeChangeOwner *owner_24;
} BattleActorResolveModeChangeObject;

extern int battle_actor_may_start_action(BattleActorResolveModeChangeObject *object, s16 mode);
extern s16 battle_actor_find_record_with_callback(BattleActorResolveModeChangeOwner *owner, s16 mode, s16 sentinel,
                       int arg3);

s32 battle_actor_resolve_mode_change(BattleActorResolveModeChangeObject *object)
{
    BattleActorResolveModeChangeOwner *owner = object->owner_24;
    BattleActorResolveModeChangeState *state = owner->state_4C;
    s16 mode = 2;
    s16 sentinel = -1;
    s16 result;

    if ((state->flags_EC & 0x40000000) != 0) {
        mode = state->field_18;
        switch (mode) {
        case 0x18:
        case 0x19:
        case 0x1D:
        case 0x1E:
            sentinel = state->field_1A;
            break;
        default:
            sentinel = -1;
            break;
        }
    }

    if (battle_actor_may_start_action(object, mode) == 0) {
        return 0;
    }

    result = battle_actor_find_record_with_callback(owner, mode, sentinel, 0);
    if (result >= 0) {
        if (state->field_06 != mode) {
            state->field_04 = 0;
            state->field_1C = state->field_06;
            state->field_06 = mode;
            state->field_08 = sentinel;
            state->field_12 = 0;
            state->field_E8 = state->field_E4;
            state->field_E4 = result;
            state->field_134 = 0;
            state->flags_EC &= ~0x00020000u;
            return 1;
        }
    }

    return 0;
}
