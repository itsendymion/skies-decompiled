typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPostType6Tag12Block {
    u32 field_00;
    u8 data_04[0x14];
    u16 field_18;
    u8 data_1A[2];
    s32 field_1C;
    s32 field_20;
    f32 field_24;
} ScriptCmdPostType6Tag12Block;

typedef struct ScriptCmdPostType6Tag12State {
    u8 data_00[0x8];
    s32 field_08;
    u8 data_0C[0x4];
    s16 field_10;
    u8 data_12[0xA];
    u8 *cursor_1C;
    void *field_20;
    void *field_24;
    void *field_28;
    void *field_2C;
    ScriptCmdPostType6Tag12Block *block_30;
} ScriptCmdPostType6Tag12State;

typedef struct ScriptCmdPostType6Tag12Global {
    u8 data_00[0x8];
    s16 field_08;
} ScriptCmdPostType6Tag12Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
extern ScriptCmdPostType6Tag12Global field_script_state;
extern char script_cmd_post_type6_tag12_message1[];
extern char script_cmd_post_type6_tag12_message2[];

extern f32 script_eval_expression(u8 **cursor);
extern ScriptCmdPostType6Tag12Block *arena_allocate_counted_list0(s32 heap, u32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostType6Tag12State *state, u32 type, u32 identifier,
                        u32 tag, u32 instance, ScriptCmdPostType6Tag12Block *block);

s32 script_cmd_post_type6_tag12(u32 flags, ScriptCmdPostType6Tag12State *state)
{
    u32 masked_flags;
    ScriptCmdPostType6Tag12Block *block;
    u8 *cursor;
    s32 value;

    masked_flags = flags & 0xffff;
    if (flags & 1) {
        cursor = state->cursor_1C;
        block = arena_allocate_counted_list0(1, 0x44);
        if (block == 0) {
            debug_print_compiled_out(script_cmd_post_type6_tag12_message1);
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
        script_command_post_object(state, 6, block->field_18, 0x12,
                    field_script_state.field_08, block);
        state->cursor_1C = cursor;
    }

    if (masked_flags & 2) {
        block = state->block_30;
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24,
                                          state->field_28, state->field_2C);
            state->field_10++;
            if (state->field_10 == 5) {
                debug_print_compiled_out(script_cmd_post_type6_tag12_message2);
            }
        } else if (block->field_00 == 2) {
            return 0;
        }
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 1;
}
