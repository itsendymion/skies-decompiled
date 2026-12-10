typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80207A40Object {
    u32 state;
    u8 pad_04[0x14];
    u16 identifier;
    u8 pad_1A[0x2A];
} Fn80207A40Object;

typedef struct Fn80207A40State {
    u8 pad_00[8];
    s32 handle;
    Fn80207A40Object *object_0C;
    s16 retry_count;
    u8 pad_12[0xA];
    u8 *cursor;
    u32 type;
    u32 identifier;
    u32 tagged_id;
    Fn80207A40Object *object_2C;
    Fn80207A40Object *object_30;
} Fn80207A40State;

typedef struct Fn80207A40GlobalEntry {
    s32 active;
    u32 identifier;
} Fn80207A40GlobalEntry;

typedef struct Fn80207A40Global {
    u8 pad_00[0x18];
    Fn80207A40GlobalEntry entries[0x100];
} Fn80207A40Global;

__declspec(section ".sdata2") extern const f32 lbl_8034C1E0;
extern char lbl_802D50D8[];
extern char lbl_802D50FC[];
extern Fn80207A40Global field_script_state;

extern f32 script_eval_expression(u8 **cursor);
extern void debug_print_compiled_out(char *format, ...);
extern s16 script_slot_find_by_id(u16 identifier);
extern void *field_message_post(u32 type, u32 identifier, u32 tagged_id,
                         Fn80207A40Object *object);
extern Fn80207A40Object *script_object_post_tag0d(Fn80207A40State *state, u32 identifier);
extern s32 script_task_queue_tag0d(u32 identifier);

s32 script_cmd_create_event_object(u32 flags, Fn80207A40State *state)
{
    u16 flag_bits;
    u8 *cursor;
    s32 value;
    s32 i;
    s16 index;
    Fn80207A40Object *object;
    Fn80207A40Object *cleanup_object;

    flag_bits = (u16)flags;

    if (flags & 1) {
        cursor = (u8 *)state->cursor;
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = cursor;
        if (value == 0x10000) {
            for (i = 0; i < 0x100; i++) {
                if (field_script_state.entries[i].active != 0) {
                    script_task_queue_tag0d(field_script_state.entries[i].identifier);
                }
            }
            return 0;
        }
        script_object_post_tag0d(state, value);
    }

    if (flag_bits & 2) {
        object = state->object_30;
        if (state->handle == 0) {
            state->handle = (s32)field_message_post(state->type, state->identifier,
                                              state->tagged_id, state->object_2C);
            state->retry_count++;
            if (state->retry_count == 5) {
                debug_print_compiled_out(lbl_802D50D8, object->identifier);
            }
        } else if (object->state == 2) {
            index = script_slot_find_by_id(object->identifier);
            if (index != -1) {
                field_script_state.entries[index].active = 0;
            } else {
                debug_print_compiled_out(lbl_802D50FC, object->identifier);
            }
            return 0;
        }
    }

    if (flag_bits & 8) {
        cleanup_object = state->object_30;
        index = script_slot_find_by_id(cleanup_object->identifier);
        if (index != -1) {
            field_script_state.entries[index].active = 0;
        } else {
            debug_print_compiled_out(lbl_802D50FC, cleanup_object->identifier);
        }
    }
    return 1;
}
