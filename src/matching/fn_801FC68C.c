typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdParseRouteObjectObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 count;
    u8 *entries;
} ScriptCmdParseRouteObjectObject;

typedef struct ScriptCmdParseRouteObjectState {
    u8 pad_00[8];
    s32 handle;
    u8 pad_0C[4];
    s16 retry_count;
    u8 pad_12[0xA];
    u32 cursor;
    void *handle_arg0;
    void *handle_arg1;
    void *handle_arg2;
    void *handle_arg3;
    ScriptCmdParseRouteObjectObject *object;
} ScriptCmdParseRouteObjectState;

typedef struct ScriptCmdParseRouteObjectGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdParseRouteObjectGlobal;

extern char script_transition_messages[];
extern const f32 lbl_8034C1A0;
extern const f32 lbl_8034C1B0;
extern const f32 lbl_8034C1DC;
extern ScriptCmdParseRouteObjectGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void *field_record_find_first(u32 kind, u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdParseRouteObjectState *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdParseRouteObjectObject *object);

s32 script_cmd_parse_route_object(u32 flags, ScriptCmdParseRouteObjectState *state) {
    u32 offset;
    u16 flag_bits;
    ScriptCmdParseRouteObjectObject *object;
    u8 *entries;
    u32 i;
    char *messages;
    u8 *cursor;
    s32 value;

    flag_bits = (u16)flags;
    messages = script_transition_messages;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(messages + 0x460);
        }
        state->object = object;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = value;
        {
            u32 *word = (u32 *)cursor;

            cursor += 4;
            object->count = *word;
        }
        entries = arena_allocate_counted_list0(1, object->count * 0x30);
        if (entries == 0) {
            debug_print_compiled_out(messages + 0x478);
        }
        object->entries = entries;

        for (i = 0, offset = 0; i < object->count; offset += 0x30, i++) {
            *(f32 *)(object->entries + offset) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x4) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x8) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x18) = script_eval_expression(&cursor);

            if (lbl_8034C1A0 == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7fffffff;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(object->entries + offset + 0x1C) = value;

            if (lbl_8034C1A0 == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7fffffff;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(object->entries + offset + 0x20) = value;
            *(f32 *)(object->entries + offset + 0x24) = script_eval_expression(&cursor);

            if (lbl_8034C1A0 == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7fffffff;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(object->entries + offset + 0x28) = value;

            if (lbl_8034C1A0 == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7fffffff;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            *(s32 *)(object->entries + offset + 0x2C) = value;

            if (lbl_8034C1B0 == *(f32 *)(object->entries + offset)) {
                *(f32 *)(object->entries + offset) = lbl_8034C1DC;
            }
            if (lbl_8034C1B0 == *(f32 *)(object->entries + offset + 0x4)) {
                *(f32 *)(object->entries + offset + 0x4) = lbl_8034C1DC;
            }
            if (lbl_8034C1B0 == *(f32 *)(object->entries + offset + 0x8)) {
                *(f32 *)(object->entries + offset + 0x8) = lbl_8034C1DC;
            }
        }
        state->cursor = (u32)cursor;

        if (flag_bits & 4) {
            if (field_record_find_first(6, object->identifier) != 0) {
                if (entries != 0) {
                    arena_free_list0(entries);
                }
                if (object != 0) {
                    arena_free_list0(object);
                }
                return 0;
            }
        }

        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 7, field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        ScriptCmdParseRouteObjectObject *current = state->object;

        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(messages + 0x494);
            }
        } else if (current->state == 2) {
            if (current->entries != 0) {
                arena_free_list0(current->entries);
                current->entries = 0;
            }
            return 0;
        }
    }

    if (flag_bits & 8) {
        ScriptCmdParseRouteObjectObject *current = state->object;

        if (current->entries != 0) {
            arena_free_list0(current->entries);
            current->entries = 0;
        }
        return 1;
    }

    return 1;
}
