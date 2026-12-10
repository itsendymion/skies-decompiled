typedef signed short s16;
typedef unsigned int u32;

typedef struct FlagBlock {
    char pad0[0x4A];
    s16 mode;
    char pad4C[0xA0];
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

int battle_actor_state_allows_mode(Outer *obj);

/* Derives request bits from the actor request word +0xF4: bit 31 (cleared
   when battle_actor_state_allows_mode accepts) drives +0xEC 0x40; bit 30 drives +0xEC 0x20 for
   modes 4, 5 and 8. */
void battle_actor_derive_request_bits(Outer *obj) {
    FlagBlock *flags = obj->inner->flags;

    if (battle_actor_state_allows_mode(obj) != 0) {
        flags->flags_f4 &= 0x7FFFFFFFu;
    }

    if (flags->flags_f4 & 0x80000000u) {
        flags->flags_ec |= 0x40;
    } else {
        flags->flags_ec &= ~0x40u;
    }

    if (flags->flags_f4 & 0x40000000u) {
        s16 mode = flags->mode;

        switch (mode) {
        case 4:
        case 5:
        case 8:
            flags->flags_ec |= 0x20;
            break;
        default:
            flags->flags_ec &= ~0x20u;
            break;
        }
    } else {
        flags->flags_ec &= ~0x20u;
    }
}
