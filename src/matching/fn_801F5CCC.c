typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptCmdGotoStream {
    u8 padding_00[0x1C];
    u8 *cursor_1C;
} ScriptCmdGotoStream;

extern void __stwbrx(u32 value, void *base, int offset);

int script_cmd_goto(void *unused, ScriptCmdGotoStream *stream) {
    u8 *cursor;
    u32 value;

    (void)unused;
    cursor = stream->cursor_1C;
    cursor += 4;
    value = *(u32 *)cursor;
    if (value > 0x10000 && value < 0xFFFF0000) {
        __stwbrx(value, cursor, 0);
    }
    value = *(u32 *)cursor;
    cursor += value & ~3U;
    stream->cursor_1C = cursor;
    return 0;
}
