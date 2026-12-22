typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdLoadRoutePathObject {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[2];
    u32 count;
    u8 *entries;
    void *path_24;
} ScriptCmdLoadRoutePathObject;

typedef struct ScriptCmdLoadRoutePathTarget {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} ScriptCmdLoadRoutePathTarget;

typedef struct ScriptCmdLoadRoutePathActor {
    u8 pad_00[0x1D8];
    ScriptCmdLoadRoutePathTarget **node_1D8;
} ScriptCmdLoadRoutePathActor;

typedef struct ScriptCmdLoadRoutePathRecord {
    u8 pad_00[0x24];
    ScriptCmdLoadRoutePathActor *actor_24;
} ScriptCmdLoadRoutePathRecord;

typedef struct ScriptCmdLoadRoutePathState {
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
    ScriptCmdLoadRoutePathObject *object;
} ScriptCmdLoadRoutePathState;

typedef struct ScriptCmdLoadRoutePathGlobal {
    u8 pad_00[8];
    s16 next_id;
} ScriptCmdLoadRoutePathGlobal;

extern const f32 lbl_8034C1A0;
extern char script_transition_messages[];
extern ScriptCmdLoadRoutePathGlobal field_script_state;
extern ScriptCmdLoadRoutePathActor *player_actor;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void *field_record_find_first(u32 kind, u32 identifier);
extern s32 field_message_post(void *arg0, void *arg1, void *arg2, void *arg3);
extern ScriptCmdLoadRoutePathRecord *field_index_spawned_object(u32 key);
extern void script_path_snap_ground(s32 count, void *records, ScriptCmdLoadRoutePathTarget *target);
extern void *spline_path_build(s32 count, void *records, f32 *initial);
extern void spline_path_free(void *path);
extern void script_command_post_object(ScriptCmdLoadRoutePathState *state, s32 type, s32 identifier,
                        s32 tag, s32 instance, ScriptCmdLoadRoutePathObject *object);

s32 script_cmd_load_route_path(u32 flags, ScriptCmdLoadRoutePathState *state) {
    u32 offset;
    u16 flag_bits;
    ScriptCmdLoadRoutePathObject *object;
    u8 *entries;
    char *messages;
    u8 *cursor;
    s32 value;
    ScriptCmdLoadRoutePathRecord *lookup;
    ScriptCmdLoadRoutePathTarget **node;
    void *path;
    ScriptCmdLoadRoutePathActor *actor;
    ScriptCmdLoadRoutePathTarget *target;
    u32 i;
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
            debug_print_compiled_out(messages + 0x90);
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
            debug_print_compiled_out(messages + 0xA8);
        }
        object->entries = entries;

        for (i = 0, offset = 0; i < object->count; offset += 0x30, i++) {
            *(f32 *)(object->entries + offset) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x4) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x8) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0xC) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x10) = script_eval_expression(&cursor);
            *(f32 *)(object->entries + offset + 0x14) = script_eval_expression(&cursor);
            *(s32 *)(object->entries + offset + 0x28) = 0x7fffffff;
            *(f32 *)(object->entries + offset + 0x18) = script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        if (object->identifier == 0xFFFF) {
            actor = player_actor;
        } else {
            lookup = field_index_spawned_object(object->identifier);
            if (lookup == 0) {
                return 0;
            }
            actor = lookup->actor_24;
        }
        node = actor->node_1D8;
        if (node != 0) {
            target = node[2];
            if (target == 0) {
                target = (ScriptCmdLoadRoutePathTarget *)actor;
            }
            saved_x = target->x_38;
            saved_y = target->y_3C;
            saved_z = target->z_40;
            {
                /* Scratch copy of each node's +0x4 height while the path is built. */
                f32 *heights;
                s32 k;

                heights = arena_allocate_counted_list0(1, object->count * 4);
                for (k = 0; k < object->count; k++) {
                    heights[k] = *(f32 *)(object->entries + k * 0x30 + 0x4);
                }
                script_path_snap_ground(object->count, object->entries, target);
                path = spline_path_build(object->count, object->entries, &target->x_38);
                object->path_24 = path;
                if (path == 0) {
                    return 0;
                }
                for (i = 0; i < object->count; i++) {
                    *(f32 *)(object->entries + i * 0x30 + 0x4) = heights[i];
                }
                if (heights != 0) {
                    arena_free_list0(heights);
                }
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
        script_command_post_object(state, 6, object->identifier, 0x21, field_script_state.next_id, object);
    }

    if (flag_bits & 2) {
        ScriptCmdLoadRoutePathObject *current = state->object;

        if (state->handle == 0) {
            state->handle = field_message_post(state->handle_arg0, state->handle_arg1,
                                        state->handle_arg2, state->handle_arg3);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(messages + 0xC4);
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
        ScriptCmdLoadRoutePathObject *current = state->object;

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
