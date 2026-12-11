typedef unsigned int u32;
typedef unsigned char u8;

struct ScriptCmdClearFlag80StructInner {
    u32 flags;
};

struct ScriptCmdClearFlag80Struct {
    u8 unk0[0x1D8];
    struct ScriptCmdClearFlag80StructInner *inner;
};

/*
 * Script command 0x2C (actor_message_table): clears state flag 0x80.
 */
int script_cmd_clear_flag80(struct ScriptCmdClearFlag80Struct *self) {
    struct ScriptCmdClearFlag80StructInner *inner = self->inner;
    int result = 0;

    inner->flags &= ~0x80;
    return result;
}
