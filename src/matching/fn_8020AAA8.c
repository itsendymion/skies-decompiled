typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdMessagePanelSlidePayload {
    u32 field_00;
    s32 value_04;
    u8 *text_08;
} ScriptCmdMessagePanelSlidePayload;

typedef struct ScriptCmdMessagePanelSlideBlock {
    f32 x_00;
    f32 y_04;
    s32 state_08;
    ScriptCmdMessagePanelSlidePayload *payload_0C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    s16 field_18;
} ScriptCmdMessagePanelSlideBlock;

typedef struct ScriptCmdMessagePanelSlideParsedValues {
    s32 first;
    s32 second;
} ScriptCmdMessagePanelSlideParsedValues;

typedef struct ScriptCmdMessagePanelSlideState {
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
    ScriptCmdMessagePanelSlideBlock *block_30;
} ScriptCmdMessagePanelSlideState;

typedef struct ScriptCmdMessagePanelSlideGlobal {
    char pad_0000[0x8];
    s16 field_0008;
    char pad_000A[0x153A];
    s32 table_1544[0x21];
    s32 field_15C8;
} ScriptCmdMessagePanelSlideGlobal;

extern char script_messages_constants[];
extern s16 quest_log_entries[];
extern const f32 lbl_8034C248;
extern const f32 lbl_8034C24C;
extern const f32 lbl_8034C250;
extern const f32 lbl_8034C254;
extern const f32 lbl_8034C258;
extern const f32 lbl_8034C25C;
extern ScriptCmdMessagePanelSlideGlobal field_script_state;
extern s32 message_panel_table_index;
extern ScriptCmdMessagePanelSlidePayload *message_panel_slide_payload;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern ScriptCmdMessagePanelSlideBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *block);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object_unlinked(ScriptCmdMessagePanelSlideState *state, s32 arg1, s32 arg2,
                        s32 arg3, s16 arg4, ScriptCmdMessagePanelSlidePayload *payload);
extern void route_archive_load(void);
extern void resource_strip_draw_shifted(f32 x, f32 y);
extern void route_archive_release(void);
extern void quest_log_layout_lines(ScriptCmdMessagePanelSlideBlock *block);
extern u32 strlen(u8 *str);

s32 script_cmd_message_panel_slide(u32 flags, ScriptCmdMessagePanelSlideState *state) {
    u8 *cursor;
    ScriptCmdMessagePanelSlideBlock *block;
    s32 first;
    u16 flag_bits;
    u8 *payload;
    char *message_base;
    f32 dx;
    f32 dy;
    s32 second;
    message_base = script_messages_constants;
    flag_bits = (u16)flags;

    if (flags & 1) {
        block = arena_allocate_counted_list0(1, 0x1c);
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            first = 0x7fffffff;
        } else {
            first = (s32)script_eval_expression(&cursor);
        }
        field_script_state.table_1544[message_panel_table_index] = first;

        payload = cursor;
        cursor += 4;
        state->cursor_1C = (u32)cursor;
        payload += *(u32 *)payload & ~3;
        if (*(u32 *)payload == 9) {
            payload += 4;
            while (*(u32 *)payload != 0x1d) {
                payload += 4;
            }
            payload += 4;
        } else {
            debug_print_compiled_out(message_base + 0xcbc);
        }

        field_script_state.field_15C8 = 1;
        if (block == 0) {
            debug_print_compiled_out(message_base + 0xcd8);
        }

        message_panel_slide_payload = arena_allocate_tracked(0xc);
        message_panel_slide_payload->field_00 = 0;
        message_panel_slide_payload->value_04 = second;
        if (second != 0x7fffffff) {
            u8 *end = payload + strlen(payload);
            end[-2] = 0x5c;
            end[-1] = 0x63;
        }
        message_panel_slide_payload->text_08 = payload;

        block->x_00 = lbl_8034C24C;
        block->y_04 = lbl_8034C250;
        block->state_08 = 0;
        block->field_12 = quest_log_entries[0x10];
        block->field_10 = 0;
        block->field_14 = 0;
        block->field_16 = field_script_state.table_1544[message_panel_table_index];
        block->field_18 = 0;
        block->payload_0C = message_panel_slide_payload;
        state->block_30 = block;
        route_archive_load();
    }

    if (flag_bits & 2) {
        block = state->block_30;
        switch (block->state_08) {
        case 0:
            block->state_08++;
            /* fall through */
        case 1:
            dx = lbl_8034C25C * -block->x_00;
            dy = lbl_8034C254 * (lbl_8034C258 + block->y_04);
            block->x_00 += dx;
            block->y_04 += dy;
            if (block->y_04 >= lbl_8034C258) {
                block->y_04 = lbl_8034C258;
            }
            if (block->x_00 <= lbl_8034C258) {
                block->state_08++;
                script_command_post_object_unlinked(state, 5, 0, 0, field_script_state.field_0008, block->payload_0C);
            }
            resource_strip_draw_shifted(block->x_00, lbl_8034C258);
            quest_log_layout_lines(block);
            break;
        case 2:
            resource_strip_draw_shifted(lbl_8034C250, lbl_8034C258);
            quest_log_layout_lines(block);
            break;
        }

        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24,
                                          state->field_28, state->field_2C);
            state->count_10++;
            if (state->count_10 == 5) {
                debug_print_compiled_out(message_base + 0xcf4);
            }
        } else if (block->payload_0C->field_00 == 2) {
            field_script_state.field_15C8 = 0;
            route_archive_release();
            arena_free_list0_clone(message_panel_slide_payload);
            return 0;
        }
    }

    if (flag_bits & 8) {
        field_script_state.field_15C8 = 0;
        return 0;
    }

    return 1;
}
