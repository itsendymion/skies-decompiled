typedef float f32;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x68];
    f32 value_68;
    char pad_6C[0x80];
    u32 flags_EC;
} BattleActorPendingBit31DoneInner;

typedef struct {
    char pad_00[0x4C];
    BattleActorPendingBit31DoneInner *inner_4C;
} BattleActorPendingBit31DoneMiddle;

typedef struct {
    char pad_00[0x24];
    BattleActorPendingBit31DoneMiddle *middle_24;
} BattleActorPendingBit31DoneRoot;

extern f32 lbl_80348A74;

/* Returns 1 unless bit 31 of the state block's flags_EC is set and
   value_68 is still below 1.0f (lbl_80348A74). Reaching 1.0f clears bit 31
   and returns 1. Many actor-turn callers poll it. */
u32 battle_actor_pending_bit31_done(BattleActorPendingBit31DoneRoot *root) {
    BattleActorPendingBit31DoneInner *inner = root->middle_24->inner_4C;

    if (!(inner->flags_EC & 0x80000000)) {
        return 1;
    }

    if (inner->value_68 >= lbl_80348A74) {
        u32 cleared_flags = inner->flags_EC & 0x7FFFFFFF;
        u32 result = 1;
        inner->flags_EC = cleared_flags;
        return result;
    }

    return 0;
}
