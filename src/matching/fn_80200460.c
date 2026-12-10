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
extern void scene_light_set_directional(s32 identifier, f32 first, f32 second, f32 third,
                        f32 fourth, f32 fifth, f32 sixth);

s32 script_cmd_camera_track2(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        u8 *global = field_script_state;
        s32 limit;
        u16 count;
        u8 *entry = global;
        s32 index;
        s32 total;
        f32 sentinel = lbl_8034C1E0;

        *(u32 *)(global + 0xC9C) = 0;
        {
            u32 *header = (u32 *)cursor;
            cursor = (u8 *)(header + 1);
            count = (u16)(*header + 1);
        }
        *(u16 *)(global + 0xC88) = count;
        limit = count - 1;
        total = 0;
        index = 0;
        *(f32 *)(global + 0xF18) = scene_lights[0x15C / 4];
        *(f32 *)(global + 0xF1C) = scene_lights[0x160 / 4];
        *(f32 *)(global + 0xF20) = scene_lights[0x164 / 4];
        *(f32 *)(global + 0xF0C) = scene_lights[0x148 / 4];
        *(f32 *)(global + 0xF10) = scene_lights[0x14C / 4];
        *(f32 *)(global + 0xF14) = scene_lights[0x150 / 4];

        while (index < limit) {
            s32 value;

            *(f32 *)(entry + 0xF30) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xF34) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xF38) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xF3C) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xF40) = script_eval_expression(&cursor);
            *(f32 *)(entry + 0xF44) = script_eval_expression(&cursor);
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(entry + 0xF24) = value;
            index += 1;
            total += *(s32 *)(entry + 0xF24);
            entry += 0x24;
        }

        /* Close the sequence with the first entry, then include it in the total. */
        *(s32 *)(field_script_state + 0xF00 + count * 0x24) =
            *(u32 *)(field_script_state + 0xF24);
        total += *(u32 *)(field_script_state + 0xF24);
        *(s32 *)(field_script_state + 0xCB8) = total;
        state->cursor = (u32)cursor;
        if (*(u32 *)(field_script_state + 0xF24) == 0) {
            *(s32 *)(field_script_state + 0xC70) = 0;
            *(u16 *)(field_script_state + 0xC88) = 0;
            scene_light_set_directional(1, *(f32 *)(field_script_state + 0xF30),
                        *(f32 *)(field_script_state + 0xF34),
                        *(f32 *)(field_script_state + 0xF38),
                        *(f32 *)(field_script_state + 0xF3C),
                        *(f32 *)(field_script_state + 0xF40),
                        *(f32 *)(field_script_state + 0xF44));
        } else {
            *(s32 *)(field_script_state + 0xC70) = 1;
        }
    }
    return 0;
}
