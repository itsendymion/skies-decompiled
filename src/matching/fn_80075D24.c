typedef float f32;
typedef unsigned int u32;

typedef struct {
    char pad_00[0x68];
    f32 value_68;
    char pad_6C[0x84];
    u32 flags_F0;
} BattleActorMirrorZeroValueFlagInner;

typedef struct {
    char pad_00[0x4C];
    BattleActorMirrorZeroValueFlagInner *inner_4C;
} BattleActorMirrorZeroValueFlagMiddle;

typedef struct {
    char pad_00[0x24];
    BattleActorMirrorZeroValueFlagMiddle *middle_24;
} BattleActorMirrorZeroValueFlagRoot;

extern f32 lbl_80348A70;

/* Mirrors "value_68 == 0.0f" into bit 2 of flags_F0 of the task's state
   block (task +0x24 -> +0x4C). Caller: battle_character_draw_and_advance. */
void battle_actor_mirror_zero_value_flag(BattleActorMirrorZeroValueFlagRoot *root) {
    BattleActorMirrorZeroValueFlagInner *inner = root->middle_24->inner_4C;

    /* lbl_80348A70 is 0.0f. */
    if (lbl_80348A70 == inner->value_68) {
        inner->flags_F0 |= 2;
        return;
    }

    if (inner->flags_F0 & 2) {
        inner->flags_F0 &= ~2;
    }
}
