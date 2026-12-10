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
extern void scene_light_set_point(s32 identifier, f32 first, f32 second, f32 third,
                        f32 fourth, f32 fifth, f32 sixth, f32 seventh,
                        f32 eighth);

s32 script_cmd_camera_track0(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        u8 *global = field_script_state;
        s32 limit;
        u16 count;
        u8 *entry = global;
        s32 index;
        s32 total;
        f32 sentinel = lbl_8034C1E0;

        *(u32 *)(global + 0xC94) = 0;
        {
            u32 *header = (u32 *)cursor;
            cursor = (u8 *)(header + 1);
            count = (u16)(*header + 1);
        }
        *(u16 *)(global + 0xC84) = count;
        limit = count - 1;
        total = 0;
        index = 0;
        *(f32 *)(global + 0xCD8) = scene_lights[7];
        *(f32 *)(global + 0xCDC) = scene_lights[8];
        *(f32 *)(global + 0xCE0) = scene_lights[9];
        *(f32 *)(global + 0xCCC) = scene_lights[2];
        *(f32 *)(global + 0xCD0) = scene_lights[3];
        *(f32 *)(global + 0xCD4) = scene_lights[4];
        *(f32 *)(global + 0xCE8) = scene_lights[5];
        *(f32 *)(global + 0xCEC) = scene_lights[6];

        while (index < limit) {
            s32 value;

            *(f32 *)(entry + 0xCF0) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xCF4) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xCF8) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xD0C) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xD10) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xCFC) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xD00) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xD04) = script_eval_expression(&cursor);
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(entry + 0xCE4) = value;
            index += 1;
            total += *(s32 *)(entry + 0xCE4);
            entry += 0x24;
        }

        /* Close the sequence with the first entry, then include it in the total. */
        *(s32 *)(field_script_state + 0xCC0 + count * 0x24) =
            *(u32 *)(field_script_state + 0xCE4);
        total += *(u32 *)(field_script_state + 0xCE4);
        *(s32 *)(field_script_state + 0xCB0) = total;
        state->cursor = (u32)cursor;
        if (*(u32 *)(field_script_state + 0xCE4) == 0) {
            *(s32 *)(field_script_state + 0xC68) = 0;
            *(u16 *)(field_script_state + 0xC84) = 0;
            scene_light_set_point(1, *(f32 *)(field_script_state + 0xCF0),
                        *(f32 *)(field_script_state + 0xCF4),
                        *(f32 *)(field_script_state + 0xCF8),
                        *(f32 *)(field_script_state + 0xD0C),
                        *(f32 *)(field_script_state + 0xD10),
                        *(f32 *)(field_script_state + 0xCFC),
                        *(f32 *)(field_script_state + 0xD00),
                        *(f32 *)(field_script_state + 0xD04));
        } else {
            *(s32 *)(field_script_state + 0xC68) = 1;
        }
    }
    return 0;
}
