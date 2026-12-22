typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdPrintMesBlock {
    u32 field_00;
    s32 value_04;
    u8 *payload_08;
} ScriptCmdPrintMesBlock;

typedef struct ScriptCmdPrintMesState {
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
    ScriptCmdPrintMesBlock *block_30;
} ScriptCmdPrintMesState;

typedef struct ScriptCmdPrintMesGlobal {
    char pad_0000[0x8];
    s16 field_0008;
    char pad_000A[0x15BE];
    s32 field_15C8;
} ScriptCmdPrintMesGlobal;

extern char script_print_command_template[];
extern f32 lbl_8034C1E0;
extern ScriptCmdPrintMesGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdPrintMesBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object_unlinked(ScriptCmdPrintMesState *state, s32 arg1, s32 arg2, s32 arg3, s16 arg4, ScriptCmdPrintMesBlock *block);
extern u32 strlen(u8 *str);

/* Script opcode 0x90 ("scptPRINT MES", script_opcode_table handler): post the text after
 * a 9 ... 0x1D label frame as a type-5 message with an optional value, then poll
 * until the message block reports state 2. */
s32 script_cmd_print_mes(u32 flags, ScriptCmdPrintMesState *state) {
    u8 *cursor;
    u8 *record;
    ScriptCmdPrintMesBlock *block;
    s32 value;
    u8 *payload;
    char *message_base;
    u16 flag_bits;

    message_base = script_print_command_template;
    flag_bits = (u16)flags;

    /* Message 1 (parse, from script_command_parse): read operands, build and post the message block. */
    if (flags & 1) {
        record = (u8 *)(state->cursor_1C + 4);
        cursor = record;
        cursor = cursor + 4;
        /* Optional value; the FLT_MAX sentinel selects 0x7FFFFFFF (none). */
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        state->cursor_1C = (u32)cursor;
        payload = record + (*(u32 *)record & ~3);
        /* Label frame: skip from tag 9 to the 0x1D terminator; the text follows. */
        if (*(u32 *)payload == 9) {
            payload += 4;
            while (*(u32 *)payload != 0x1d) {
                payload += 4;
            }
            payload += 4;
        } else {
            /* "scptPRINT MES: NO LABEL!"; the unskipped payload is used. */
            debug_print_compiled_out(message_base + 0x884);
        }

        /* Busy flag: a script message is in progress. */
        field_script_state.field_15C8 = 1;
        block = arena_allocate_counted_list0(1, 0xC);
        if (block == 0) {
            debug_print_compiled_out(message_base + 0x8A0);
        }

        state->block_30 = block;
        block->field_00 = 0;
        block->value_04 = value;
        /* With a value, the text's last two bytes are rewritten in place to "\c". */
        if (value != 0x7fffffff) {
            u8 *end = payload + strlen(payload);
            end[-2] = 0x5C;
            end[-1] = 0x63;
        }
        block->payload_08 = payload;
        /* Post as type 5; +0x08 receives the field_message_post queue result, +0x20..+0x2C the post words. */
        script_command_post_object_unlinked(state, 5, 0, 0, field_script_state.field_0008, block);
    }

    /* Message 2 (tick, from field_script_runtime_tick): retry the post until the queue accepts it, then wait for block state 2 (message finished). */
    if (flag_bits & 2) {
        block = state->block_30;
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24, state->field_28, state->field_2C);
            state->count_10++;
            /* Logged once on the fifth failed post; retries continue. */
            if (state->count_10 == 5) {
                debug_print_compiled_out(message_base + 0x8C0);
            }
        } else if (block->field_00 == 2) {
            field_script_state.field_15C8 = 0;
            return 0;
        }
    }

    /* Message 8 (destruct): drop the busy flag. */
    if (flag_bits & 8) {
        field_script_state.field_15C8 = 0;
        return 0;
    }

    return 1;
}
