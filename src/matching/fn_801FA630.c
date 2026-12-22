typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdJumpToActorPayload ScriptCmdJumpToActorPayload;

typedef struct ScriptCmdJumpToActorObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 field_1C;
    u8 pad_20[0x14];
    void *resource_34;
    ScriptCmdJumpToActorPayload *payload_38;
    u8 pad_3C[8];
} ScriptCmdJumpToActorObject;

struct ScriptCmdJumpToActorPayload {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0C[0xC];
    f32 field_18;
    s32 field_1C;
    s32 field_20;
    f32 field_24;
    s32 field_28;
    s32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    u8 pad_3C[0xC];
    f32 field_48;
    s32 field_4C;
    s32 field_50;
    f32 field_54;
    s32 field_58;
    s32 field_5C;
    f32 field_60;
    f32 field_64;
    f32 field_68;
    u8 pad_6C[0xC];
    f32 field_78;
    s32 field_7C;
    s32 field_80;
    f32 field_84;
    s32 field_88;
    s32 field_8C;
};

typedef struct ScriptCmdJumpToActorState {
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
    ScriptCmdJumpToActorObject *object;
} ScriptCmdJumpToActorState;

typedef struct ScriptCmdJumpToActorGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdJumpToActorGlobal;

extern char script_transition_messages[];
extern const f32 lbl_8034C1A0;
extern ScriptCmdJumpToActorGlobal field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void *field_record_find_first(u32 kind, u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern void script_command_post_object(ScriptCmdJumpToActorState *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdJumpToActorObject *object);

s32 script_cmd_jump_to_actor(u32 flags, ScriptCmdJumpToActorState *state) {
    u16 flag_bits;
    ScriptCmdJumpToActorObject *object;
    void *resource;
    ScriptCmdJumpToActorPayload *payload;
    u8 *cursor;
    s32 value;
    char *message_base;

    message_base = script_transition_messages;
    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(message_base + 0x1A8);
        }
        state->object = object;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->identifier = value;
        object->field_1C = 1;

        resource = arena_allocate_counted_list0(1, 0x30);
        if (resource == 0) {
            debug_print_compiled_out(message_base + 0x1C0);
        }
        object->resource_34 = resource;

        payload = arena_allocate_counted_list0(1, 0x90);
        if (resource == 0) {
            debug_print_compiled_out(message_base + 0x1DC);
        }
        object->payload_38 = payload;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_58 = value;
        object->payload_38->field_00 = script_eval_expression(&cursor);
        object->payload_38->field_04 = script_eval_expression(&cursor);
        object->payload_38->field_08 = script_eval_expression(&cursor);
        object->payload_38->field_18 = lbl_8034C1A0;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_1C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_20 = value;
        object->payload_38->field_24 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_28 = value;
        object->payload_38->field_2C = 1;
        object->payload_38->field_30 = lbl_8034C1A0;
        object->payload_38->field_34 = script_eval_expression(&cursor);
        object->payload_38->field_38 = lbl_8034C1A0;
        object->payload_38->field_48 = lbl_8034C1A0;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_4C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_50 = value;
        object->payload_38->field_54 = script_eval_expression(&cursor);
        object->payload_38->field_5C = 1;
        object->payload_38->field_60 = script_eval_expression(&cursor);
        object->payload_38->field_64 = script_eval_expression(&cursor);
        object->payload_38->field_68 = script_eval_expression(&cursor);
        object->payload_38->field_78 = lbl_8034C1A0;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_7C = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_80 = value;
        object->payload_38->field_84 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        object->payload_38->field_88 = value;
        object->payload_38->field_8C = 1;
        state->cursor = (u32)cursor;

        if (flag_bits & 4) {
            if (field_record_find_first(6, object->identifier) != 0) {
                arena_free_list0(resource);
                arena_free_list0(payload);
                arena_free_list0(object);
                return 0;
            }
        }

        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0x18,
                    field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        ScriptCmdJumpToActorObject *current = state->object;

        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(message_base + 0x1FC);
            }
        } else if (current->state == 2) {
            if (current->resource_34 != 0) {
                arena_free_list0(current->resource_34);
                current->resource_34 = 0;
            }
            if (current->payload_38 != 0) {
                arena_free_list0(current->payload_38);
                current->payload_38 = 0;
            }
            return 0;
        }
    }

    if (flag_bits & 8) {
        object = state->object;
        if (object->resource_34 != 0) {
            arena_free_list0(object->resource_34);
            object->resource_34 = 0;
        }
        if (object->payload_38 != 0) {
            arena_free_list0(object->payload_38);
            object->payload_38 = 0;
        }
        return 1;
    }

    return 1;
}
