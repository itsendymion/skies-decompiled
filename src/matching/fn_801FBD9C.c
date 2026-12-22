typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPostType6Tag14Block {
    u32 field_00;
    u8 pad_04[0x14];
    u16 field_18;
    u8 pad_1A[2];
    s32 field_1C;
    s32 field_20;
    f32 field_24;
} ScriptCmdPostType6Tag14Block;

typedef struct ScriptCmdPostType6Tag14State {
    u8 pad_00[0x8];
    s32 field_08;
    u8 pad_0C[0x4];
    s16 count_10;
    u8 pad_12[0xA];
    u32 cursor_1C;
    void *field_20;
    void *field_24;
    void *field_28;
    void *field_2C;
    ScriptCmdPostType6Tag14Block *block_30;
} ScriptCmdPostType6Tag14State;

typedef struct ScriptCmdPostType6Tag14Global {
    u8 pad_00[0x8];
    s16 field_08;
} ScriptCmdPostType6Tag14Global;

extern char script_cmd_post_type6_tag14_message1[];
extern char script_cmd_post_type6_tag14_message2[];
__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
extern ScriptCmdPostType6Tag14Global field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern ScriptCmdPostType6Tag14Block *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void debug_print_compiled_out(char *format, ...);
extern void script_command_post_object(ScriptCmdPostType6Tag14State *state, u32 type, u32 identifier,
                        u32 tag, u32 instance, ScriptCmdPostType6Tag14Block *block);

s32 script_cmd_post_type6_tag14(u32 flags, ScriptCmdPostType6Tag14State *state) {
    u16 flag_bits;
    u8 *cursor;
    ScriptCmdPostType6Tag14Block *block;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor_1C;
        block = arena_allocate_counted_list0(1, 0x44);
        if (block == 0) {
            debug_print_compiled_out(script_cmd_post_type6_tag14_message1);
        }
        state->block_30 = block;
        cursor += 4;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->field_18 = (u16)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->field_1C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->field_20 = value;

        block->field_24 = script_eval_expression(&cursor);
        block->field_00 = 0;
        script_command_post_object(state, 6, block->field_18, 0x14,
                    field_script_state.field_08, block);
        state->cursor_1C = (u32)cursor;
    }

    if (flag_bits & 2) {
        block = state->block_30;
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24,
                                          state->field_28, state->field_2C);
            state->count_10++;
            if (state->count_10 == 5) {
                debug_print_compiled_out(script_cmd_post_type6_tag14_message2);
            }
        } else if (block->field_00 == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
