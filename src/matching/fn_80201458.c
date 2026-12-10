typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern u8 *actor_find_by_id(u16 identifier);

s32 script_cmd_set_actors_value(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u32 *cursor = (u32 *)state->cursor;
        s32 value;
        s32 count;
        s32 index;
        f32 sentinel;

        cursor += 1;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 1;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression((u8 **)&cursor);
        }

        count = *cursor++;
        sentinel = lbl_8034C1E0;
        index = 0;
        while (index < count) {
            s32 identifier;
            u8 *member;

            if (sentinel == *(f32 *)cursor) {
                cursor += 1;
                identifier = 0x7FFFFFFF;
            } else {
                identifier = (s32)script_eval_expression((u8 **)&cursor);
            }
            member = actor_find_by_id((u16)identifier);
            if (member == 0) {
                state->cursor = (u32)cursor;
                return 0;
            }
            *(s32 *)(member + 0x2C) = value;
            member = *(u8 **)(member + 0x1D8);
            if (member != 0) {
                member = *(u8 **)(member + 8);
                if (member != 0) {
                    *(s32 *)(member + 0x2C) = value;
                }
            }
            index += 1;
        }
        state->cursor = (u32)cursor;
        return 0;
    }
    return 1;
}
