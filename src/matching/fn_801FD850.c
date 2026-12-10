typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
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

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8** cursor);
extern void world_map_set_explored_grid(s32 value);

s32 script_cmd_set_explored_grid(u32 flags, ParserState* state)
{
    u16 masked_flags = flags;
    u8* cursor;
    s32 value;

    if (flags & 1) {
        cursor = Cursor(state) + 4;
        if (lbl_8034C1E0 == *(f32*)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        world_map_set_explored_grid(value);
        SetCursor(state, cursor);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
