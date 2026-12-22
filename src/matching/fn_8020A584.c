typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

typedef struct ScriptCmdMessageOffsetBlock {
    u32 state_00;
    u32 field_04;
    u32 value_08;
    u32 payload_0C;
} ScriptCmdMessageOffsetBlock;

typedef struct ScriptCmdMessageOffsetState {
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
    ScriptCmdMessageOffsetBlock *block_30;
} ScriptCmdMessageOffsetState;

typedef struct ScriptCmdMessageOffsetGlobal {
    u8 pad_0000[0x8];
    s16 field_0008;
    u8 pad_000A[0x155E];
    u32 result_1568;
    u8 pad_156C[0x5C];
    s32 busy_15C8;
} ScriptCmdMessageOffsetGlobal;

extern f32 lbl_8034C1E0;
extern ScriptCmdMessageOffsetGlobal field_script_state;
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdMessageOffsetBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern f32 script_eval_expression(u8 **cursor);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object_unlinked(ScriptCmdMessageOffsetState *state, s32 arg1, s32 arg2, s32 arg3,
                        s16 arg4, ScriptCmdMessageOffsetBlock *block);
extern char script_cmd_message_offset_message1[];
extern char script_cmd_message_offset_message2[];

s32 script_cmd_message_offset(u32 flags, ScriptCmdMessageOffsetState *state) {
    u8 *cursor;
    u8 *record;
    s32 value;
    ScriptCmdMessageOffsetBlock *block;
    u8 *payload;
    u16 flag_bits;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        record = cursor;
        payload = record + *(u32 *)record;
        cursor = record + 4;
        state->cursor_1C = (u32)cursor;

        field_script_state.busy_15C8 = 1;
        block = arena_allocate_counted_list0(1, 0x10);
        if (block == 0) {
            debug_print_compiled_out(script_cmd_message_offset_message1);
        }

        state->block_30 = block;
        block->state_00 = 0;
        block->value_08 = value;
        block->payload_0C = (u32)payload;
        script_command_post_object_unlinked(state, 5, 0, 1, field_script_state.field_0008, block);
    }

    if (flag_bits & 2) {
        block = state->block_30;
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24,
                                          state->field_28, state->field_2C);
            state->count_10++;
            if (state->count_10 == 5) {
                debug_print_compiled_out(script_cmd_message_offset_message2);
            }
        } else if (block->state_00 == 2) {
            field_script_state.busy_15C8 = 0;
            field_script_state.result_1568 = block->value_08;
            return 0;
        }
    }

    if (flag_bits & 8) {
        field_script_state.busy_15C8 = 0;
        return 0;
    }

    return 1;
}
