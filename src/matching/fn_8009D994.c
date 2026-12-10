typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8009D994Resource {
    u32 pad_00;
    u32 count_04;
} Fn8009D994Resource;

typedef struct Fn8009D994Entry {
    u32 value_00;
    u32 value_04;
    u32 value_08;
} Fn8009D994Entry;

typedef struct Fn8009D994Pair {
    u32 entry;
    u32 resource;
} Fn8009D994Pair;

typedef struct Fn8009D994Payload {
    char pad_000[0x1A0];
    u32 active_1A0;
} Fn8009D994Payload;

typedef struct Fn8009D994Object {
    char pad_000[0x1C];
    f32 field_01C;
    char pad_020[0x18];
    f32 vector_038[3];
    f32 vector_044[3];
    f32 vector_050[3];
    char pad_05C[0x88];
    u32 handle_0E4;
    Fn8009D994Resource *resource_0E8;
    u32 value_0EC;
    char pad_0F0[0x10];
    Fn8009D994Entry *table_100;
    char pad_104[0x72];
    u16 flags_176;
    char pad_178[0x0C];
    s32 field_184;
    char pad_188[0x04];
    f32 frame_18C;
    f32 step_190;
    char pad_194[0x04];
    s32 done_198;
    char pad_19C[0x2C];
    struct Fn8009D994Context *context_1C8;
    char pad_1CC[0x0C];
    Fn8009D994Payload *payload_1D8;
} Fn8009D994Object;

typedef struct Fn8009D994ContextEntry {
    s32 value_00;
    char pad_04[0x0C];
    u32 value_10;
    char pad_14[0x04];
    u32 value_18;
} Fn8009D994ContextEntry;

typedef struct Fn8009D994Context {
    char pad_00[0x10];
    Fn8009D994ContextEntry *entry_10;
} Fn8009D994Context;

extern const f32 lbl_80348D70;
extern const f32 lbl_80348D74;
extern const f32 lbl_80348D80;

extern void render_texture_select_list(void *resource);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(void *vector);
extern void render_matrix_current_rotate_euler(void *vector, s32 mode);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void model_draw_with_motions(s32 flags, u32 handle, void *resource, u32 value,
                        f32 frame);
extern void model_draw_with_staged_command(u16 flags, u32 handle);
extern void draw_context_pop(s32 mode);
extern void render_matrix_pop(void);
extern void effect_object_draw_context_push(Fn8009D994Object *object);

static inline void advance_frame(Fn8009D994Object *object) {
    object->frame_18C += object->step_190;
    if (lbl_80348D70 > object->step_190) {
        if (lbl_80348D70 > object->frame_18C) {
            object->done_198 = 1;
            object->frame_18C =
                (f32)object->resource_0E8->count_04 - lbl_80348D74;
        }
    } else if (object->frame_18C >
               (f32)object->resource_0E8->count_04 - lbl_80348D74) {
        object->done_198 = 1;
        object->frame_18C = lbl_80348D70;
    }
}

static inline void update_frame(Fn8009D994Object *object) {
    if (object->resource_0E8 != 0) {
        advance_frame(object);
    } else {
        object->done_198 = 1;
    }
}

void effect_object_draw_offset(Fn8009D994Object *object, s32 index, u32 resource) {
    Fn8009D994Payload *payload;
    Fn8009D994ContextEntry *entry;
    s32 active;

    payload = object->payload_1D8;
    if (payload != 0) {
        active = payload->active_1A0;
    } else {
        active = 1;
    }
    if (active == 0) {
        goto threshold;
    }
    if (object->field_184 == 0) {
        goto threshold;
    }
    goto update;

threshold:
    if (!(lbl_80348D80 >= object->field_01C)) {
        goto render;
    }

update:
    update_frame(object);
    return;

render:
    if (object->table_100 != 0) {
        Fn8009D994Pair pair;
        pair.resource = resource;
        pair.entry = object->table_100->value_00 + index * 12;
        render_texture_select_list(&pair);
    }
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    effect_object_draw_context_push(object);
    render_matrix_current_translate(object->vector_038);
    render_matrix_current_rotate_euler(object->vector_044, 1);
    render_matrix_scale(0, object->vector_050[0], object->vector_050[1],
                object->vector_050[2]);

    entry = object->context_1C8->entry_10;
    {
        s32 mode = entry->value_00;

        if (((mode > 5 ? entry->value_18 : 0) & ~0xFF) == 0) {
            object->flags_176 |= 0x5000;
        } else {
            object->flags_176 = (u16)(mode > 5 ? entry->value_18 : 0);
        }
    }

    if (object->resource_0E8 != 0) {
        model_draw_with_motions(object->flags_176, object->handle_0E4,
                    object->resource_0E8, object->value_0EC,
                    object->frame_18C);
        advance_frame(object);
    } else {
        model_draw_with_staged_command(object->flags_176, object->handle_0E4);
        object->done_198 = 1;
    }
    draw_context_pop(0);
    render_matrix_pop();
}
