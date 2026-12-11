typedef unsigned int u32;
typedef unsigned char u8;

struct ScriptCmdSetFlag80ValueStructInner {
    u32 flags;
    u8 unk4[0x198];
    float value;
};

struct ScriptCmdSetFlag80ValueStruct {
    u8 unk0[0x1D8];
    struct ScriptCmdSetFlag80ValueStructInner *inner;
};

struct ScriptCmdSetFlag80ValueStructArg {
    u8 unk0[0x1C];
    float value;
};

/*
 * Script command 0x2B (actor_message_table): sets state flag 0x80 and stores the
 * argument float at +0x19C.
 */
int script_cmd_set_flag80_value(struct ScriptCmdSetFlag80ValueStruct *self, struct ScriptCmdSetFlag80ValueStructArg *arg) {
    struct ScriptCmdSetFlag80ValueStructInner *inner = self->inner;
    int result = 0;

    inner->flags |= 0x80;
    inner->value = arg->value;
    return result;
}
