typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPostParamBlockBlock {
    u32 field_00;
    u8 pad_04[0x14];
    u16 field_18;
    u8 pad_1A[2];
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    u32 field_34;
} ScriptCmdPostParamBlockBlock;

typedef struct ScriptCmdPostParamBlockState {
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
    ScriptCmdPostParamBlockBlock *block_30;
} ScriptCmdPostParamBlockState;

typedef struct ScriptCmdPostParamBlockGlobal {
    u8 pad_00[0x8];
    s16 field_08;
} ScriptCmdPostParamBlockGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034C1A0;
extern ScriptCmdPostParamBlockGlobal field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern ScriptCmdPostParamBlockBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdPostParamBlockState *state, u32 type, u32 identifier,
                        u32 tag, u32 instance, ScriptCmdPostParamBlockBlock *block);

s32 script_cmd_post_param_block(u32 flags, ScriptCmdPostParamBlockState *state) {
    u8 *cursor;
    ScriptCmdPostParamBlockBlock *block;
    s32 value;
    u16 flag_bits;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor_1C;
        cursor += 4;
        block = arena_allocate_counted_list0(1, 0x44);
        state->block_30 = block;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->field_18 = (u16)value;

        block->field_1C = script_eval_expression(&cursor);
        block->field_20 = script_eval_expression(&cursor);
        block->field_24 = script_eval_expression(&cursor);
        block->field_28 = script_eval_expression(&cursor);
        block->field_2C = script_eval_expression(&cursor);
        block->field_30 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        block->field_34 = value;
        state->cursor_1C = (u32)cursor;
        block->field_00 = 0;
        script_command_post_object(state, 6, block->field_18, 0x2e,
                    field_script_state.field_08, block);
    }

    if (flag_bits & 2) {
        block = state->block_30;
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24,
                                          state->field_28, state->field_2C);
            state->count_10++;
        } else if (block->field_00 == 2) {
            return 0;
        }
    }

    if (flag_bits & 8) {
        return 1;
    }
    return 1;
}
