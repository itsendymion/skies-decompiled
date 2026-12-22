typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPostType6Tag13Block {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    s32 field_1C;
    s32 field_20;
    f32 field_24;
} ScriptCmdPostType6Tag13Block;

typedef struct ScriptCmdPostType6Tag13State {
    u8 pad_00[0x8];
    s32 handle;
    u8 pad_0C[0x4];
    s16 retry_count;
    u8 pad_12[0xA];
    u8 *cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdPostType6Tag13Block *block;
} ScriptCmdPostType6Tag13State;

typedef struct ScriptCmdPostType6Tag13Global {
    u8 pad_00[0x8];
    s16 instance;
} ScriptCmdPostType6Tag13Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
extern ScriptCmdPostType6Tag13Global field_script_state;
extern char script_cmd_post_type6_tag13_message1[];
extern char script_cmd_post_type6_tag13_message2[];

extern f32 script_eval_expression(u8 **cursor);
extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostType6Tag13State *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdPostType6Tag13Block *block);

s32 script_cmd_post_type6_tag13(u32 flags, ScriptCmdPostType6Tag13State *state) {
    u16 flag_bits;
    ScriptCmdPostType6Tag13Block *block;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = state->cursor;
        block = arena_allocate_counted_list0(1, 0x44);
        if (block == 0) {
            debug_print_compiled_out(script_cmd_post_type6_tag13_message1);
        }
        state->block = block;

        cursor += 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->identifier = (u16)value;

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
        block->state = 0;
        script_command_post_object(state, 6, block->identifier, 0x13,
                    field_script_state.instance, block);
        state->cursor = cursor;
    }

    if (flag_bits & 2) {
        block = state->block;
        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(script_cmd_post_type6_tag13_message2);
            }
        } else if (block->state == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
