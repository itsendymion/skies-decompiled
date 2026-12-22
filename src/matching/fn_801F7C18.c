typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct ScriptCmdDispatchResourceState {
    u8 pad_00[0x1c];
    u32 cursor_1C;
} ScriptCmdDispatchResourceState;

extern char *sound_file_path_prefix;
__declspec(section ".sdata2") extern const char script_sound_path_suffix[];

extern unsigned long strlen(const char *str);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void sound_track_start_loading(void *arg0);
extern void fn_8025F0B0(char *dst, const char *src);
extern void fn_8025F120(char *dst, const char *src);

s32 script_cmd_dispatch_resource(u32 flags, ScriptCmdDispatchResourceState *state)
{
    u16 masked_flags;
    u8 *base;
    u8 *cursor;
    u32 offset;
    char *name;
    char *path;

    masked_flags = flags;
    if (flags & 1) {
        base = (u8 *)state->cursor_1C;
        cursor = base + 4;
        offset = *(u32 *)(base + 4);
        name = (char *)(cursor + offset);
        state->cursor_1C = (u32)(cursor + 4);

        path = arena_allocate_counted_list0(
            1, strlen(sound_file_path_prefix) + strlen(name) + 5);
        fn_8025F120(path, sound_file_path_prefix);
        fn_8025F0B0(path, name);
        fn_8025F0B0(path, script_sound_path_suffix);
        sound_track_start_loading(path);
        if (path != 0) {
            arena_free_list0(path);
        }
    }

    return (s16)((masked_flags >> 3) & 1);
}
