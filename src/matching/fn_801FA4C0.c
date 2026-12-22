typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long size_t;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern char *sound_file_path_prefix;
__declspec(section ".sdata2") extern const char script_bpms_path_suffix[];
__declspec(section ".sdata2") extern const char script_bsms_path_suffix[];
__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
extern f32 script_eval_expression(u8 **cursor);
extern size_t strlen(const char *text);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void sound_manager_empty_stub(void *resource, u32 type, s32 value);
extern char *fn_8025F120(char *dst, const char *src);
extern char *fn_8025F0B0(char *dst, const char *src);

s16 script_cmd_dispatch_bpms_bsms(u32 flags, ParserState *state) {
    s32 value;
    char *path;
    u8 *cursor;
    u8 *entry;
    void *first;
    void *second;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        entry = cursor;
        path = (char *)(entry + *(u32 *)entry);
        cursor = entry + 4;
        state->cursor_1C = cursor;

        first = arena_allocate_counted_list0(
            1, strlen(sound_file_path_prefix) + strlen(path) + 5);
        fn_8025F120(first, sound_file_path_prefix);
        fn_8025F0B0(first, path);
        fn_8025F0B0(first, script_bpms_path_suffix);

        second = arena_allocate_counted_list0(
            1, strlen(sound_file_path_prefix) + strlen(path) + 4);
        fn_8025F120(second, sound_file_path_prefix);
        fn_8025F0B0(second, path);
        fn_8025F0B0(second, script_bsms_path_suffix);

        sound_manager_empty_stub(first, 0x42504D53, value);
        sound_manager_empty_stub(second, 0x42534D53, value);

        if (first != 0) {
            arena_free_list0(first);
        }
        if (second != 0) {
            arena_free_list0(second);
        }
    }

    return (s16)((masked_flags >> 3) & 1);
}
