typedef unsigned char u8;

typedef struct Fn8015DACCVec {
    int x;
    int y;
    int z;
} Fn8015DACCVec;

typedef struct Fn8015DACCInner {
    u8 pad0[0x8];
    void *unk8;
    u8 padC[0x60];
    Fn8015DACCVec *unk6C;
    u8 pad70[0x4];
    Fn8015DACCVec *unk74;
} Fn8015DACCInner;

typedef struct Fn8015DACCVecOwnerInner {
    Fn8015DACCVec *vec;
} Fn8015DACCVecOwnerInner;

typedef struct Fn8015DACCVecOwner {
    u8 pad0[0x20];
    Fn8015DACCVecOwnerInner *inner;
} Fn8015DACCVecOwner;

typedef struct Fn8015DACCSelf {
    u8 pad0[0x1C8];
    Fn8015DACCVecOwner *vecOwner;
    u8 pad1CC[0xC];
    Fn8015DACCInner *inner;
} Fn8015DACCSelf;

typedef struct Fn8015DACCArg {
    u8 pad0[0x1C];
    int index;
} Fn8015DACCArg;

extern Fn8015DACCVec *actor_chain_find_entry(Fn8015DACCSelf *self, int index);
extern Fn8015DACCVec *actor_chain_find_texture_name(Fn8015DACCSelf *self, Fn8015DACCVec *vec);

/*
 * Script command 3 (actor_message_table): copies the model vector entry `index`
 * into the named entry cached at state +0x74 (looked up on first use).
 */
int script_cmd_copy_model_vector(Fn8015DACCSelf *self, Fn8015DACCArg *arg) {
    Fn8015DACCInner *inner = self->inner;
    int index = arg->index;
    Fn8015DACCVec *vec;

    if (inner->unk8 == 0) {
        return 0;
    }

    if (actor_chain_find_entry(self, index) == 0) {
        return 0;
    }

    if (inner->unk74 == 0) {
        inner->unk74 = actor_chain_find_texture_name(self, self->vecOwner->inner->vec);
    }

    if (index == 0) {
        vec = inner->unk74;
        if (vec != 0) {
            *vec = *self->vecOwner->inner->vec;
        }
        return 0;
    }

    if (inner->unk74 != 0) {
        inner->unk6C = actor_chain_find_entry(self, index);
        vec = inner->unk6C;
        if (vec != 0) {
            *inner->unk74 = *vec;
        }
    }

    return 0;
}
