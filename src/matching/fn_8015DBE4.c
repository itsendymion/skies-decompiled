typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8015DBE4Vec {
    u32 x;
    u32 y;
    u32 z;
} Fn8015DBE4Vec;

typedef struct Fn8015DBE4Inner {
    u8 pad0[0x1E];
    s16 index;
    u8 pad20[0x58];
    Fn8015DBE4Vec vec;
} Fn8015DBE4Inner;

typedef struct Fn8015DBE4VecOwnerInner {
    Fn8015DBE4Vec *vec;
} Fn8015DBE4VecOwnerInner;

typedef struct Fn8015DBE4VecOwner {
    u8 pad0[0x20];
    Fn8015DBE4VecOwnerInner *inner;
} Fn8015DBE4VecOwner;

typedef struct Fn8015DBE4Self {
    u8 pad0[0x1C8];
    Fn8015DBE4VecOwner *vecOwner;
    u8 pad1CC[0xC];
    Fn8015DBE4Inner *inner;
} Fn8015DBE4Self;

typedef struct Fn8015DBE4Arg {
    u8 pad0[0x1C];
    int index;
} Fn8015DBE4Arg;

extern Fn8015DBE4Vec *actor_chain_find_texture_name(Fn8015DBE4Self *self,
                                  Fn8015DBE4Vec *vec);

/*
 * Script command 0x2D (actor_message_table): sets the state's entry index (+0x1E)
 * and seeds the inline entry copy at +0x78 when it is still empty.
 */
int script_cmd_set_entry_index(Fn8015DBE4Self *self, Fn8015DBE4Arg *arg) {
    Fn8015DBE4Inner *inner = self->inner;
    Fn8015DBE4Vec *vec;

    inner->index = arg->index;
    if (inner->vec.x == 0) {
        vec = actor_chain_find_texture_name(self, self->vecOwner->inner->vec);
        if (vec != 0) {
            inner->vec = *vec;
        }
    }
    return 0;
}
