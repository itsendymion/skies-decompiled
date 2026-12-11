typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ScriptCmdReleaseFileStream {
    u8 pad_00[0x1C];
    u8 *cursor;
} ScriptCmdReleaseFileStream;

extern void field_data_unload_base_name(void *value);

int script_cmd_release_file(u32 flags, ScriptCmdReleaseFileStream *stream) {
    if (flags & 1) {
        u8 *cursor = stream->cursor;
        u8 *payload = cursor + 4;
        u32 size = *(u32 *)(cursor + 4);

        stream->cursor = payload + 4;
        field_data_unload_base_name(payload + size);
    }
    return 0;
}
