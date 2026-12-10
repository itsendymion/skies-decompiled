typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef void (*RecordCallback)(u8 *record);

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern u8 *field_index_spawned_object(u16 identifier);

s32 script_cmd_run_entity_callbacks(u32 flags, ParserState *state) {
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u32 *cursor = (u32 *)state->cursor;
        s32 index = 0;
        f32 sentinel = lbl_8034C1E0;
        s32 count;

        cursor += 1;
        count = *cursor++;
        while (index < count) {
            s32 identifier;
            u8 *record;

            if (sentinel == *(f32 *)cursor) {
                cursor += 1;
                identifier = 0x7FFFFFFF;
            } else {
                identifier = (s32)script_eval_expression((u8 **)&cursor);
            }
            record = field_index_spawned_object((u16)identifier);
            if (record != 0) {
                record[0x19] = 0xFF;
                (*(RecordCallback *)record)(record);
            }
            index += 1;
        }
        state->cursor = (u32)cursor;
        return 0;
    }
    if ((masked_flags & 8) != 0) {
        return 0;
    }
    return 1;
}
