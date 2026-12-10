typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern u8 field_script_state[];
extern f32 lbl_8034C1E0;
extern f32 scene_lights[];
extern f32 script_eval_expression(u8 **cursor);
extern void scene_light_set_colour(s32 identifier, f32 first, f32 second, f32 third);

s32 script_cmd_camera_track1(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        u8 *global = field_script_state;
        s32 limit;
        u16 count;
        u8 *entry = global;
        s32 index;
        s32 total;
        f32 sentinel = lbl_8034C1E0;

        *(u32 *)(global + 0xC98) = 0;
        {
            u32 *header = (u32 *)cursor;
            cursor = (u8 *)(header + 1);
            count = (u16)(*header + 1);
        }
        *(u16 *)(global + 0xC86) = count;
        limit = count - 1;
        total = 0;
        index = 0;
        *(f32 *)(global + 0xDF8) = scene_lights[0x134 / 4];
        *(f32 *)(global + 0xDFC) = scene_lights[0x138 / 4];
        *(f32 *)(global + 0xE00) = scene_lights[0x13C / 4];

        while (index < limit) {
            s32 value;

            *(f32 *)(entry + 0xE1C) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xE20) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xE24) = script_eval_expression(&cursor);
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(entry + 0xE04) = value;
            index += 1;
            total += *(s32 *)(entry + 0xE04);
            entry += 0x24;
        }

        /* Close the sequence with the first entry, then include it in the total. */
        *(s32 *)(field_script_state + 0xDE0 + count * 0x24) =
            *(u32 *)(field_script_state + 0xE04);
        total += *(u32 *)(field_script_state + 0xE04);
        *(s32 *)(field_script_state + 0xCB4) = total;
        state->cursor = (u32)cursor;
        if (*(u32 *)(field_script_state + 0xE04) == 0) {
            *(s32 *)(field_script_state + 0xC6C) = 0;
            *(u16 *)(field_script_state + 0xC86) = 0;
            scene_light_set_colour(1, *(f32 *)(field_script_state + 0xE1C),
                        *(f32 *)(field_script_state + 0xE20),
                        *(f32 *)(field_script_state + 0xE24));
        } else {
            *(s32 *)(field_script_state + 0xC6C) = 1;
        }
    }
    return 0;
}
