#include "battle/boot/entry_init.h"

typedef unsigned short u16;

typedef struct ScriptCmdParticleRequestSub {
    char pad_00[0x1C];
    void *field_1C;
    void *field_20;
} ScriptCmdParticleRequestSub;

typedef struct ScriptCmdParticleRequestObj {
    u32 kind;
    char pad_04[0x14];
    u16 count;
    char pad_1A[0x2];
    ScriptCmdParticleRequestSub *sub;
} ScriptCmdParticleRequestObj;

typedef struct ScriptCmdParticleRequestState {
    char pad_00[0x8];
    s32 field_08;
    char pad_0C[0x4];
    s16 retry;
    char pad_12[0xA];
    u8 *cursor;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    ScriptCmdParticleRequestObj *obj;
} ScriptCmdParticleRequestState;

extern char particle_request_messages[];
extern s32 discovery_particle_count;
extern const f32 lbl_8034C160;
extern s16 field_script_state[];

extern void *arena_allocate_counted_list0(s32 count, s32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern f32 script_eval_expression(u8 **cursor);
extern s32 field_message_post(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void arena_free_list0(void *ptr);
extern void script_command_post_object(ScriptCmdParticleRequestState *state, s32 arg1, s32 arg2, s32 arg3, s32 arg4, ScriptCmdParticleRequestObj *obj);

s32 script_cmd_particle_request(u32 flags, ScriptCmdParticleRequestState *state) {
    u32 local_flags;
    ScriptCmdParticleRequestObj *obj;
    s32 value;
    u16 count;
    ScriptCmdParticleRequestSub *sub;
    u8 *cursor;
    char *strings;
    void *alloc;

    local_flags = flags & 0xffff;
    strings = particle_request_messages;
    obj = state->obj;

    if (local_flags & 1) {
        cursor = state->cursor + 4;
        obj = arena_allocate_counted_list0(1, 0x44);
        if (obj == 0) {
            debug_print_compiled_out(strings + 0x44, strings + 0x5C, 0x6D);
        }
        state->obj = obj;

        if (lbl_8034C160 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        obj->count = value;
        count = obj->count;

        if (lbl_8034C160 == *(f32 *)cursor) {
            cursor += 4;
        } else {
            script_eval_expression(&cursor);
        }
        state->cursor = cursor;

        sub = arena_allocate_counted_list0(1, 0x88);
        if (sub == 0) {
            debug_print_compiled_out(strings + 0x44, strings + 0x5C, 0x7C);
        }
        alloc = arena_allocate_counted_list0(1, discovery_particle_count * 0x58);
        sub->field_20 = alloc;
        if (alloc == 0) {
            debug_print_compiled_out(strings + 0x44, strings + 0x5C, 0x7F);
        }
        alloc = arena_allocate_counted_list0(1, discovery_particle_count << 6);
        sub->field_1C = alloc;
        if (alloc == 0) {
            debug_print_compiled_out(strings + 0x44, strings + 0x5C, 0x82);
        }
        obj->sub = sub;
        script_command_post_object(state, 6, count, 0x28, field_script_state[4], obj);
    }

    if (local_flags & 2) {
        if (state->field_08 == 0) {
            state->field_08 = field_message_post(state->field_20, state->field_24, state->field_28, state->field_2C);
            if (state->retry++ >= 5) {
                debug_print_compiled_out(strings + 0x6C, strings + 0x5C, 0x98);
            }
        } else if (obj->kind == 2) {
            sub = obj->sub;
            if (sub->field_1C != 0) {
                arena_free_list0(sub->field_1C);
                sub->field_1C = 0;
            }
            if (sub->field_20 != 0) {
                arena_free_list0(sub->field_20);
                sub->field_20 = 0;
            }
            if (sub != 0) {
                arena_free_list0(sub);
            }
            return 0;
        }
    }

    if (local_flags & 8) {
        sub = obj->sub;
        if (sub->field_1C != 0) {
            arena_free_list0(sub->field_1C);
            sub->field_1C = 0;
        }
        if (sub->field_20 != 0) {
            arena_free_list0(sub->field_20);
            sub->field_20 = 0;
        }
        if (sub != 0) {
            arena_free_list0(sub);
        }
        return 1;
    }

    return 1;
}
