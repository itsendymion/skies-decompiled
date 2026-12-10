typedef int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C1A0;
extern f32 script_eval_expression(u8** cursor);
extern void sound_request_stop_by_id(u32 handle);

s16 script_cmd_stop_sound_request_from3(u32 flags, ParserState* state)
{
    u16 masked_flags = flags;
    u8* cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8*)(state->cursor_1C + 4);
        if (lbl_8034C1A0 == *(f32*)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
        if ((u32)value >= 3) {
            sound_request_stop_by_id((u32)value);
        }
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
