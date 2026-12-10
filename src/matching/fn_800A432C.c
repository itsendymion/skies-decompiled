typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef union FloatOrInt {
    f32 f;
    s32 i;
} FloatOrInt;

typedef struct RawVec3 {
    f32 x;
    f32 y;
    u32 z_bits;
} RawVec3;

typedef struct Resource {
    u32 pad_00;
    u32 count_04;
} Resource;

typedef struct TableEntry {
    u32 value_00;
    u32 value_04;
    u32 value_08;
} TableEntry;

typedef struct Payload {
    char pad_000[0x1A0];
    u32 active_1A0;
} Payload;

typedef struct ContextEntry {
    s32 value_00;
    char pad_04[0x48];
    u32 mode_4C;
    char pad_50[4];
    u32 flag_54;
    char pad_58[4];
    u32 flag_5C;
} ContextEntry;

typedef struct Context {
    char pad_00[0x10];
    ContextEntry *entry_10;
} Context;

typedef struct Object {
    char pad_000[0x1C];
    f32 scale_01C;
    char pad_020[0x18];
    Vec3 vector_038;
    RawVec3 vector_044;
    Vec3 vector_050;
    char pad_05C[0x88];
    u32 handle_0E4;
    Resource *resource_0E8;
    u32 value_0EC;
    char pad_0F0[0x10];
    TableEntry *table_100;
    char pad_104[0x72];
    u16 flags_176;
    char pad_178[0x14];
    f32 frame_18C;
    f32 step_190;
    char pad_194[4];
    s32 done_198;
    char pad_19C[0x2C];
    Context *context_1C8;
    char pad_1CC[0x0C];
    Payload *payload_1D8;
    char pad_1DC[0x30];
    Vec3 vector_20C;
    s32 count_218;
    char pad_21C;
    u8 state_21D;
    u8 color_21E;
    u8 color_21F;
    u8 color_220;
    u8 use_color_221;
    u8 active_222;
    char pad_223[0x35];
    f32 threshold_258;
    void *params_25C;
} Object;

typedef struct Record {
    Vec3 position_00;
    f32 vector_0C_x;
    f32 vector_0C_y;
    FloatOrInt vector_0C_z;
    Vec3 position_18;
    char pad_24[4];
    s32 table_index_28;
    u8 intensity_2C;
    char pad_2D[3];
    f32 frame_30;
} Record;

typedef struct RenderParams {
    f32 x_00;
    f32 y_04;
    u16 table_value_08;
    char pad_0A[2];
    s32 mode_0C;
    s32 use_color_10;
    u8 intensity_14;
    u8 color_15;
    u8 color_16;
    u8 color_17;
    u16 field_18;
    u16 field_1A;
    s32 projected_1C;
} RenderParams;

extern const f32 lbl_80348DE0;
extern const f32 lbl_80348DE4;
extern const f32 lbl_80348DE8;
extern const f32 lbl_80348DEC;
extern const f32 lbl_80348DF0;
extern const f32 lbl_80348DF4;
extern const f32 lbl_80348DF8;
extern s32 object_draw_cull_off;
extern double __fabs(double value);

extern void *effect_parameter_address(void *owner, s32 type);
extern void *pair_table_first_word(void *table, s32 index, s32 count);
extern void effect_blend_mode_apply(void *params, s32 mode, u8 *value);
extern void render_matrix_project_to_screen(void *matrix, const Vec3 *input, Vec2 *output);
extern void effect_sprite_draw_facing(RenderParams *params, Record *record, s32 resource,
                       Vec3 *vector, s32 arg4, s32 arg5);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 mode);
extern void camera_angles_copy_masked(Record *record, void *vector, s32 mode);
extern void render_matrix_current_rotate_euler(void *vector, s32 mode);
extern void matrix_rotation_angles_zyx(s32 mode, void *vector);
extern void render_matrix_pop(void);
extern void effect_object_draw_offset(Object *object, s32 index, u32 resource);

static inline f32 calculate_scale(u8 intensity, f32 scale)
{
    f32 adjusted_scale = 1.0f + scale;

    return lbl_80348DF4 * (adjusted_scale * (f32)intensity) - 1.0f;
}

void effect_particle_draw(Object *object, void *owner, Record *record)
{
    ContextEntry *entry;
    s32 count;
    void *table;
    void *params;
    Vec2 screen;

    entry = object->context_1C8->entry_10;
    count = object->count_218;
    table = effect_parameter_address(owner, 0x31);
    object->frame_18C = record->frame_30;

    if (object->active_222 != 0) {
        RenderParams render;
        RenderParams *render_ptr;
        f32 threshold;
        u8 value;

        if (object->table_100 == 0) {
            goto done;
        }

        params = object->params_25C;
        render_ptr = &render;
        value = 0;
        render_ptr->x_00 = record->position_18.x;
        render_ptr->y_04 = record->position_18.y;
        render_ptr->field_1A = 0;
        render_ptr->field_18 = 0;
        if (table != 0) {
            render_ptr->table_value_08 = (u16)(u32)pair_table_first_word(
                table, record->table_index_28, count);
        } else {
            render_ptr->table_value_08 = 0;
        }
        render_ptr->intensity_14 =
            (u8)((f32)record->intensity_2C * (lbl_80348DE0 + object->scale_01C));
        render_ptr->projected_1C = (s32)object->table_100;
        if (object->use_color_221 != 0) {
            render_ptr->use_color_10 = 1;
            render_ptr->color_15 = object->color_21E;
            render_ptr->color_16 = object->color_21F;
            render_ptr->color_17 = object->color_220;
        } else {
            render_ptr->use_color_10 = 0;
        }
        effect_blend_mode_apply(params, entry->mode_4C, &value);
        render_ptr->intensity_14 =
            (u8)((f32)((s32)render_ptr->intensity_14 * value) / lbl_80348DE4);
        if (entry->mode_4C == 3) {
            render_ptr->mode_0C = 1;
        } else {
            render_ptr->mode_0C = 0;
        }

        threshold = object->threshold_258;
        render_matrix_project_to_screen(0, &record->position_00, &screen);
        if (screen.x < lbl_80348DE8 + threshold &&
            screen.x > -threshold &&
            screen.y < lbl_80348DEC + threshold &&
            screen.y > -threshold) {
            effect_sprite_draw_facing(render_ptr, record, record->vector_0C_z.i,
                       &object->vector_050, 0, 0);
        }

        if (object->resource_0E8 != 0) {
            object->frame_18C += object->step_190;
            if (lbl_80348DF0 > object->step_190) {
                if (lbl_80348DF0 > object->frame_18C) {
                    object->done_198 = 1;
                    object->frame_18C =
                        (f32)object->resource_0E8->count_04 - lbl_80348DE0;
                }
            } else if (object->frame_18C >
                       (f32)object->resource_0E8->count_04 - lbl_80348DE0) {
                object->done_198 = 1;
                object->frame_18C = lbl_80348DF0;
            }
        }
    } else {
        Vec3 saved_038 = object->vector_038;
        RawVec3 saved_044 = object->vector_044;
        f32 threshold;
        s32 saved_global;
        u32 resource;

        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        if (entry->flag_54 != 0) {
            camera_angles_copy_masked(record, &object->vector_044, 3);
            object->vector_044.z_bits = (u32)record->vector_0C_z.i;
            render_matrix_current_rotate_euler(&object->vector_044, 1);
        } else {
            render_matrix_current_rotate_euler(&object->vector_20C, 0);
            render_matrix_current_rotate_euler((Vec3 *)&record->vector_0C_x, 0);
        }
        matrix_rotation_angles_zyx(0, &object->vector_044);
        render_matrix_pop();

        object->vector_038 = record->position_00;
        object->vector_050 = record->position_18;
        object->scale_01C =
            calculate_scale(record->intensity_2C, object->scale_01C);
        saved_global = object_draw_cull_off;
        object_draw_cull_off = 1;
        threshold = object->threshold_258;
        render_matrix_project_to_screen(0, &object->vector_038, &screen);
        if (screen.x < lbl_80348DE8 + threshold &&
            screen.x > -threshold &&
            screen.y < lbl_80348DEC + threshold &&
            screen.y > -threshold) {
            if (object->table_100 != 0) {
                resource = object->table_100->value_04;
            } else {
                resource = 0;
            }
            if (table != 0) {
                effect_object_draw_offset(object,
                            (s32)pair_table_first_word(table, record->table_index_28,
                                            count),
                            resource);
            } else {
                effect_object_draw_offset(object, 0, resource);
            }
        }
        object_draw_cull_off = saved_global;

        if (entry->flag_5C == 0 && object->resource_0E8 != 0 &&
            object->state_21D != 3) {
            if (object->state_21D == 1) {
                object->frame_18C = lbl_80348DF0;
            } else if (object->state_21D == 2) {
                object->frame_18C =
                    (f32)object->resource_0E8->count_04 - lbl_80348DE0;
            }

            if (lbl_80348DF0 < object->step_190) {
                if (object->frame_18C >=
                    (f32)object->resource_0E8->count_04 - lbl_80348DF8) {
                    object->step_190 = lbl_80348DF0;
                    object->state_21D = 3;
                } else if (object->frame_18C + object->step_190 >
                           (f32)object->resource_0E8->count_04 -
                               lbl_80348DE0) {
                    object->state_21D = 2;
                }
            } else if (object->frame_18C < __fabs(object->step_190)) {
                if (lbl_80348DF0 != object->frame_18C) {
                    object->state_21D = 1;
                } else {
                    object->step_190 = lbl_80348DF0;
                    object->state_21D = 3;
                }
            } else if (object->frame_18C + object->step_190 < lbl_80348DF0) {
                object->state_21D = 1;
            }
        }

        object->vector_038 = saved_038;
        object->vector_044 = saved_044;
    }

done:
    record->frame_30 = object->frame_18C;
}
