typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
extern f32 script_eval_expression(u8 **cursor);
extern void music_queue_request(s32 arg0, s32 arg1, s32 arg2);

s16 script_cmd_music_request(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    s8 first;
    s8 second;
    s32 value;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
        } else {
            script_eval_expression(&cursor);
        }

        state->cursor_1C = cursor;
        music_queue_request(0, first, second);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
