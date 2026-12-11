typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ScriptCmdSetEntryIndexVec {
    u32 x;
    u32 y;
    u32 z;
} ScriptCmdSetEntryIndexVec;

typedef struct ScriptCmdSetEntryIndexInner {
    u8 pad0[0x1E];
    s16 index;
    u8 pad20[0x58];
    ScriptCmdSetEntryIndexVec vec;
} ScriptCmdSetEntryIndexInner;

typedef struct ScriptCmdSetEntryIndexVecOwnerInner {
    ScriptCmdSetEntryIndexVec *vec;
} ScriptCmdSetEntryIndexVecOwnerInner;

typedef struct ScriptCmdSetEntryIndexVecOwner {
    u8 pad0[0x20];
    ScriptCmdSetEntryIndexVecOwnerInner *inner;
} ScriptCmdSetEntryIndexVecOwner;

typedef struct ScriptCmdSetEntryIndexSelf {
    u8 pad0[0x1C8];
    ScriptCmdSetEntryIndexVecOwner *vecOwner;
    u8 pad1CC[0xC];
    ScriptCmdSetEntryIndexInner *inner;
} ScriptCmdSetEntryIndexSelf;

typedef struct ScriptCmdSetEntryIndexArg {
    u8 pad0[0x1C];
    int index;
} ScriptCmdSetEntryIndexArg;

extern ScriptCmdSetEntryIndexVec *actor_chain_find_texture_name(ScriptCmdSetEntryIndexSelf *self,
                                  ScriptCmdSetEntryIndexVec *vec);

/*
 * Script command 0x2D (actor_message_table): sets the state's entry index (+0x1E)
 * and seeds the inline entry copy at +0x78 when it is still empty.
 */
int script_cmd_set_entry_index(ScriptCmdSetEntryIndexSelf *self, ScriptCmdSetEntryIndexArg *arg) {
    ScriptCmdSetEntryIndexInner *inner = self->inner;
    ScriptCmdSetEntryIndexVec *vec;

    inner->index = arg->index;
    if (inner->vec.x == 0) {
        vec = actor_chain_find_texture_name(self, self->vecOwner->inner->vec);
        if (vec != 0) {
            inner->vec = *vec;
        }
    }
    return 0;
}
