typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState ParserState;

static inline u8* Cursor(ParserState* state)
{
    return *(u8**)((u8*)state + 0x1C);
}

static inline void SetCursor(ParserState* state, u8* cursor)
{
    *(u8**)((u8*)state + 0x1C) = cursor;
}

extern const f32 lbl_8034C1E0;

extern f32 script_eval_expression(u8** cursor);
extern void fade_layer_set_target_id(u16 value);

s32 script_cmd_fog_fade_value(u32 flags, ParserState* state)
{
    if ((flags & 1) != 0) {
        u8* cursor = Cursor(state) + 4;
        s32 value;

        if (lbl_8034C1E0 == *(f32*)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        fade_layer_set_target_id(value);
        SetCursor(state, cursor);
    }
    return 0;
}
