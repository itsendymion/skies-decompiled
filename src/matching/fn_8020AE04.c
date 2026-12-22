typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ScriptCmdSenninBlock {
    u32 field_00;
    char pad_04[0x4];
    u8 *payload_08;
} ScriptCmdSenninBlock;

typedef struct ScriptCmdSenninState {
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
    ScriptCmdSenninBlock *block_30;
} ScriptCmdSenninState;

typedef struct ScriptCmdSenninGlobal {
    char pad_0000[0x8];
    s16 field_0008;
    char pad_000A[0x15BE];
    s32 field_15C8;
} ScriptCmdSenninGlobal;

extern char script_cmd_sennin_message1[];
extern char script_cmd_sennin_message2[];
extern ScriptCmdSenninGlobal field_script_state;

extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdSenninBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *ptr);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object_unlinked(ScriptCmdSenninState *state, s32 arg1, s32 arg2, s32 arg3, s16 arg4, ScriptCmdSenninBlock *block);
extern u8 *script_statistics_text_build(s32 type, u8 *cursor);

/* Script opcode 0x105 ("scptSENNIN", script_opcode_table handler): post the kind-100
 * text from script_statistics_text_build (discovery count) as a type-5 message, poll until it
 * finishes, then free the text. */
s32 script_cmd_sennin(u32 flags, ScriptCmdSenninState *state) {
    u8 *cursor;
    ScriptCmdSenninBlock *block;
    u8 *payload;
    u16 flag_bits;

    flag_bits = (u16)flags;

    /* Message 1 (parse, from script_command_parse): read operands, build and post the message block. */
    if (flags & 1) {
        cursor = (u8 *)state->cursor_1C;
        state->cursor_1C = (u32)(cursor + 4);
        /* script_statistics_text_build takes only the kind; the cursor argument is ignored. */
        payload = script_statistics_text_build(0x64, cursor);

        /* Busy flag: a script message is in progress. */
        field_script_state.field_15C8 = 1;
        block = arena_allocate_counted_list0(1, 0xC);
        if (block == 0) {
            debug_print_compiled_out(script_cmd_sennin_message1);
        }

        state->block_30 = block;
        block->field_00 = 0;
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
            if (state->count_10 == 5) {
                debug_print_compiled_out(script_cmd_sennin_message2);
            }
        } else if (block->field_00 == 2) {
            field_script_state.field_15C8 = 0;
            if (block->payload_08 != 0) {
                arena_free_list0(block->payload_08);
                block->payload_08 = 0;
            }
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
