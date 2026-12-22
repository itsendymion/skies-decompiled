typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdRoutePathTag17Object {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 count;
    u8 *entries;
    void *path_24;
} ScriptCmdRoutePathTag17Object;

typedef struct ScriptCmdRoutePathTag17Target {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} ScriptCmdRoutePathTag17Target;

typedef struct ScriptCmdRoutePathTag17Node {
    u8 pad_00[8];
    ScriptCmdRoutePathTag17Target *target_08;
} ScriptCmdRoutePathTag17Node;

typedef struct ScriptCmdRoutePathTag17Actor {
    u8 pad_00[0x1D8];
    ScriptCmdRoutePathTag17Node *node_1D8;
} ScriptCmdRoutePathTag17Actor;

typedef struct ScriptCmdRoutePathTag17Record {
    u8 pad_00[0x24];
    ScriptCmdRoutePathTag17Actor *actor_24;
} ScriptCmdRoutePathTag17Record;

typedef struct ScriptCmdRoutePathTag17State {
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
    ScriptCmdRoutePathTag17Object *object;
} ScriptCmdRoutePathTag17State;

typedef struct ScriptCmdRoutePathTag17Global {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdRoutePathTag17Global;

extern char script_transition_messages[];
extern const f32 lbl_8034C1A0;
extern const f32 lbl_8034C1B0;
extern const f32 lbl_8034C1DC;
extern ScriptCmdRoutePathTag17Global field_script_state;
extern ScriptCmdRoutePathTag17Actor *player_actor;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void *field_record_find_first(u32 kind, u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern ScriptCmdRoutePathTag17Record *field_index_spawned_object(u32 key);
extern void script_path_snap_ground(s32 count, void *records, ScriptCmdRoutePathTag17Target *target);
extern void *spline_path_build(s32 count, void *records, f32 *initial);
extern void spline_path_free(void *path);
extern void script_command_post_object(ScriptCmdRoutePathTag17State *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdRoutePathTag17Object *object);

s32 script_cmd_route_path_tag17(u32 flags, ScriptCmdRoutePathTag17State *state) {
    u32 offset;
    u16 flag_bits;
    ScriptCmdRoutePathTag17Object *object;
    u8 *entries;
    u32 i;
    char *messages;
    u8 *cursor;
    s32 value;
    ScriptCmdRoutePathTag17Record *lookup;
    ScriptCmdRoutePathTag17Node *node;
    ScriptCmdRoutePathTag17Actor *actor;
    s32 k;
    f32 *heights;
    ScriptCmdRoutePathTag17Target *target;
    f32 saved_x;
    f32 saved_y;
    f32 saved_z;

    flag_bits = (u16)flags;
    messages = script_transition_messages;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        object = arena_allocate_counted_list0(1, 0x44);
        if (object == 0) {
            debug_print_compiled_out(messages + 0x21C);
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
        object->path_24 = 0;
        entries = arena_allocate_counted_list0(1, object->count * 0x30);
        if (entries == 0) {
            debug_print_compiled_out(messages + 0x234);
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

        if (object->identifier == 0xFFFF) {
            actor = player_actor;
        } else {
            lookup = field_index_spawned_object(object->identifier);
            actor = lookup->actor_24;
        }
        node = actor->node_1D8;
        if (node != 0) {
            target = node->target_08;
            if (target == 0) {
                target = (ScriptCmdRoutePathTag17Target *)actor;
            }
            saved_x = target->x_38;
            saved_y = target->y_3C;
            saved_z = target->z_40;
            heights = arena_allocate_counted_list0(1, object->count * 4);
            for (k = 0; k < object->count; k++) {
                heights[k] = *(f32 *)(object->entries + k * 0x30 + 0x4);
            }
            script_path_snap_ground(object->count, object->entries, target);
            object->path_24 = spline_path_build(object->count, object->entries, &target->x_38);
            for (i = 0; i < object->count; i++) {
                *(f32 *)(object->entries + i * 0x30 + 0x4) = heights[i];
            }
            if (heights != 0) {
                arena_free_list0(heights);
            }
            target->x_38 = saved_x;
            target->y_3C = saved_y;
            target->z_40 = saved_z;
        }

        if (flag_bits & 4) {
            if (field_record_find_first(6, object->identifier) != 0) {
                arena_free_list0(entries);
                arena_free_list0(object);
                return 0;
            }
        }

        object->state = 0;
        script_command_post_object(state, 6, object->identifier, 0x17, field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        ScriptCmdRoutePathTag17Object *current = state->object;

        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(messages + 0x254);
            }
        } else if (current->state == 2) {
            spline_path_free(current->path_24);
            if (current->entries != 0) {
                arena_free_list0(current->entries);
                current->entries = 0;
            }
            return 0;
        }
    }

    if (flag_bits & 8) {
        ScriptCmdRoutePathTag17Object *current = state->object;

        if (current->path_24 != 0) {
            spline_path_free(current->path_24);
        }
        if (current->entries != 0) {
            arena_free_list0(current->entries);
            current->entries = 0;
        }
        return 1;
    }

    return 1;
}
