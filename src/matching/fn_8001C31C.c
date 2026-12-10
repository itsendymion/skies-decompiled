typedef unsigned int u32;

typedef struct FlagBlock {
    char pad0[0xEC];
    u32 flags_ec;
    u32 flags_f0;
    u32 flags_f4;
} FlagBlock;

typedef struct Inner {
    char pad0[0x4C];
    FlagBlock *flags;
} Inner;

typedef struct Outer {
    char pad0[0x24];
    Inner *inner;
} Outer;

/* Clears the actor's pending action request bits (+0xEC 0x60, +0xF0
   0x04000000) and the request word +0xF4. */
void battle_actor_clear_pending_action_bits(Outer *obj) {
    u32 zero = 0;
    FlagBlock *flags = obj->inner->flags;
    flags->flags_ec &= ~0x60u;
    flags->flags_f0 &= ~0x04000000u;
    flags->flags_f4 = zero;
}
