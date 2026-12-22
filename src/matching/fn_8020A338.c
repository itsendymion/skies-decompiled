typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ScriptCmdMessagePayloadBlock {
    u32 field_00;
    s32 value_04;
    s32 value_08;
    u8 *payload_0C;
} ScriptCmdMessagePayloadBlock;

typedef struct ScriptCmdMessagePayloadParsedValues {
    s32 first;
    s32 second;
} ScriptCmdMessagePayloadParsedValues;

typedef struct ScriptCmdMessagePayloadState {
    char pad_00[0x8];
    s32 field_08;
    char pad_0C[0x4];
    s16 count_10;
    char pad_12[0xA];
    u32 cursor_1C;
    void *field_20;
    void *field_24;
    void *field_28;
    void *field_2C;
    ScriptCmdMessagePayloadBlock *block_30;
} ScriptCmdMessagePayloadState;

typedef struct ScriptCmdMessagePayloadGlobal {
    char pad_0000[0x8];
    s16 field_0008;
    char pad_000A[0x155E];
    s32 field_1568;
    char pad_156C[0x5C];
    s32 field_15C8;
} ScriptCmdMessagePayloadGlobal;

extern char script_print_command_template[];
extern float lbl_8034C1E0;
extern ScriptCmdMessagePayloadGlobal field_script_state;

extern float script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdMessagePayloadBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object_unlinked(ScriptCmdMessagePayloadState *state, s32 arg1, s32 arg2,
                        s32 arg3, s16 arg4, ScriptCmdMessagePayloadBlock *block);
extern u32 strlen(u8 *str);

s32 script_cmd_message_payload(u32 flags, ScriptCmdMessagePayloadState *state) {
    u8 *cursor;
    ScriptCmdMessagePayloadBlock *block;
    ScriptCmdMessagePayloadParsedValues values;
    u16 flag_bits;
    u8 *payload;
    char *message_base;
    message_base = script_print_command_template;
    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C1E0 == *(float *)cursor) {
            cursor += 4;
            values.first = 0x7fffffff;
        } else {
            values.first = (s32)script_eval_expression(&cursor);
        }

        payload = cursor;
        cursor += 4;
        if (lbl_8034C1E0 == *(float *)cursor) {
            cursor += 4;
            values.second = 0x7fffffff;
        } else {
            values.second = (s32)script_eval_expression(&cursor);
        }

        state->cursor_1C = (u32)cursor;
        payload += *(u32 *)payload & ~3;
        if (*(u32 *)payload == 9) {
            payload += 4;
            while (*(u32 *)payload != 0x1d) {
                payload += 4;
            }
            payload += 4;
        } else {
            debug_print_compiled_out(message_base + 0x828);
        }

        field_script_state.field_15C8 = 1;
        block = arena_allocate_counted_list0(1, 0x10);
        if (block == 0) {
            debug_print_compiled_out(message_base + 0x844);
        }

        state->block_30 = block;
        block->field_00 = 0;
        block->value_08 = values.first;
        block->value_04 = values.second;
        if (values.second != 0x7fffffff) {
            u8 *end = payload + strlen(payload);
            end[-2] = 0x5c;
            end[-1] = 0x63;
        }
        block->payload_0C = payload;
        script_command_post_object_unlinked(state, 5, 0, 1, field_script_state.field_0008, block);
    }

    if (flag_bits & 2) {
        block = state->block_30;
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24,
                                          state->field_28, state->field_2C);
            state->count_10++;
            if (state->count_10 == 5) {
                debug_print_compiled_out(message_base + 0x860);
            }
        } else if (block->field_00 == 2) {
            field_script_state.field_15C8 = 0;
            field_script_state.field_1568 = block->value_08;
            return 0;
        }
    }

    if (flag_bits & 8) {
        field_script_state.field_15C8 = 0;
        return 0;
    }

    return 1;
}
