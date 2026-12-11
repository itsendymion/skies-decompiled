typedef unsigned char u8;

typedef struct ScriptCmdCopyModelVectorVec {
    int x;
    int y;
    int z;
} ScriptCmdCopyModelVectorVec;

typedef struct ScriptCmdCopyModelVectorInner {
    u8 pad0[0x8];
    void *unk8;
    u8 padC[0x60];
    ScriptCmdCopyModelVectorVec *unk6C;
    u8 pad70[0x4];
    ScriptCmdCopyModelVectorVec *unk74;
} ScriptCmdCopyModelVectorInner;

typedef struct ScriptCmdCopyModelVectorVecOwnerInner {
    ScriptCmdCopyModelVectorVec *vec;
} ScriptCmdCopyModelVectorVecOwnerInner;

typedef struct ScriptCmdCopyModelVectorVecOwner {
    u8 pad0[0x20];
    ScriptCmdCopyModelVectorVecOwnerInner *inner;
} ScriptCmdCopyModelVectorVecOwner;

typedef struct ScriptCmdCopyModelVectorSelf {
    u8 pad0[0x1C8];
    ScriptCmdCopyModelVectorVecOwner *vecOwner;
    u8 pad1CC[0xC];
    ScriptCmdCopyModelVectorInner *inner;
} ScriptCmdCopyModelVectorSelf;

typedef struct ScriptCmdCopyModelVectorArg {
    u8 pad0[0x1C];
    int index;
} ScriptCmdCopyModelVectorArg;

extern ScriptCmdCopyModelVectorVec *actor_chain_find_entry(ScriptCmdCopyModelVectorSelf *self, int index);
extern ScriptCmdCopyModelVectorVec *actor_chain_find_texture_name(ScriptCmdCopyModelVectorSelf *self, ScriptCmdCopyModelVectorVec *vec);

/*
 * Script command 3 (actor_message_table): copies the model vector entry `index`
 * into the named entry cached at state +0x74 (looked up on first use).
 */
int script_cmd_copy_model_vector(ScriptCmdCopyModelVectorSelf *self, ScriptCmdCopyModelVectorArg *arg) {
    ScriptCmdCopyModelVectorInner *inner = self->inner;
    int index = arg->index;
    ScriptCmdCopyModelVectorVec *vec;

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
