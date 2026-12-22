typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct State {
    u8 pad_00[4];
    u32 status;
    u8 pad_08[0x14];
    u32 cursor_1C;
    u8 pad_20[0x10];
    char *name;
} State;

extern char *sound_file_path_prefix;
__declspec(section ".sdata2") extern const char script_sound_path_suffix[];

extern unsigned long strlen(const char *str);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern int sound_track_none_loading(void *unused_path);
extern void fn_8025F0B0(char *dst, const char *src);
extern void fn_8025F120(char *dst, const char *src);

extern int __cntlzw(u32 value);

s32 script_cmd_wait_resource(u32 flags, State *state)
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

        state->status = 0;
        state->name = name;
    }
    if (masked_flags & 2) {
        path = arena_allocate_counted_list0(
            1, strlen(sound_file_path_prefix) + strlen(state->name) + 5);
        fn_8025F120(path, sound_file_path_prefix);
        fn_8025F0B0(path, state->name);
        fn_8025F0B0(path, script_sound_path_suffix);
        if (sound_track_none_loading(path) != 0) {
            state->name = 0;
            if (path != 0) {
                arena_free_list0(path);
            }
            return 0;
        }
        if (path != 0) {
            arena_free_list0(path);
        }
    }

    /* The script completion predicate is one when bit 3 is clear. */
    return (u32)__cntlzw(masked_flags & 8) >> 5;
}
