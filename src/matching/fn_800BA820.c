typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct PutmodelExDrawSpriteNode PutmodelExDrawSpriteNode;

struct PutmodelExDrawSpriteNode {
    Vec3f position_00;
    Vec3f rotation_0C;
    Vec3f scale_18;
    f32 value_24;
    f32 value_28;
    s16 value_2C;
    s16 value_2E;
    f32 timer_30;
    PutmodelExDrawSpriteNode *next_34;
};

typedef struct PutmodelExDrawSpriteRecord {
    u8 pad_00[4];
    u32 count_04;
} PutmodelExDrawSpriteRecord;

typedef struct PutmodelExDrawSpriteOwner {
    u8 pad_000[0x1C];
    f32 value_01C;
    u8 pad_020[0x18];
    Vec3f position_038;
    Vec3f rotation_044;
    Vec3f scale_050;
    f32 factor_05C;
    f32 factor_060;
    u8 pad_064[4];
    u8 matrix_068[0x80];
    PutmodelExDrawSpriteRecord *record_0E8;
    u8 pad_0EC[0xA0];
    f32 timer_18C;
    f32 step_190;
    u8 pad_194[4];
    s32 flag_198;
    u8 pad_19C[0x68];
    s16 delta_204;
    s16 delta_206;
    s16 offset_208;
    s16 offset_20A;
    Vec3f vector_20C;
    u8 pad_218[0x48];
    PutmodelExDrawSpriteNode *nodes_260;
} PutmodelExDrawSpriteOwner;

typedef struct PutmodelExDrawSpriteOutput {
    f32 x_00;
    f32 y_04;
    s16 value_08;
    u8 pad_0A[0x0A];
    s8 value_14;
    u8 pad_15[3];
    s16 offset_18;
    s16 offset_1A;
} PutmodelExDrawSpriteOutput;

typedef struct PutmodelExDrawSpriteContext {
    u32 flags_000;
    s32 value_004;
    u32 value_008;
    u8 pad_00C[4];
    s32 value_010;
    u32 value_014;
    u8 pad_018[0x1C];
    Vec3f vector_034;
    u8 pad_040[0x30];
    PutmodelExDrawSpriteOutput output_070;
    u8 pad_08C[4];
    u8 record_090[0x68];
    s8 kind_0F8;
    u8 alpha_0F9;
    u8 pad_0FA[0x16];
    s16 limit_110;
    s16 extra_112;
    s16 counter_114;
    s16 interval_116;
    u8 pad_118[8];
    f32 factor_120;
} PutmodelExDrawSpriteContext;

__declspec(section ".sdata2") extern const f32 lbl_80348F80;

extern s16 pair_table_first_word(u32 a, u32 b, s32 c);
extern void matrix_rotation_angles_yxz(s32 mode, Vec3f *rotation);
extern void matrix_rotation_angles_zyx(s32 mode, void *matrix);
extern void camera_angles_copy_masked(Vec3f *position, Vec3f *rotation, s32 mode);
extern void effect_quad_draw_offset(PutmodelExDrawSpriteOutput *output, Vec3f *position, Vec3f *rotation);
extern void putmodel_ex_draw_sprite_afterimages(PutmodelExDrawSpriteOwner *owner, PutmodelExDrawSpriteContext *context);
extern s32 draw_context_push(void *record);
extern void draw_context_pop(void *record);
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_allocate_counted_list0(s32 kind, s32 size);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 mode);
extern void render_matrix_pop(void);
extern void render_matrix_push(void);
extern void render_matrix_current_rotate_euler(Vec3f *vector, s32 mode);
extern void render_set_clamped_wrap(s32 mode);

void putmodel_ex_draw_sprite(PutmodelExDrawSpriteOwner *owner, PutmodelExDrawSpriteContext *context)
{
    PutmodelExDrawSpriteOutput *output;
    void *record;
    PutmodelExDrawSpriteNode *node;
    f32 amount;

    output = &context->output_070;
    record = context->record_090;
    owner->offset_208 += owner->delta_204;
    owner->offset_20A += owner->delta_206;
    if (owner->offset_208 < -0xFF) {
        owner->offset_208 += 0x1FF;
    }
    if (owner->offset_208 > 0xFF) {
        owner->offset_208 -= 0x1FF;
    }
    if (owner->offset_20A < -0xFF) {
        owner->offset_20A += 0x1FF;
    }
    if (owner->offset_20A > 0xFF) {
        owner->offset_20A -= 0x1FF;
    }
    output->offset_18 = owner->offset_208;
    output->offset_1A = owner->offset_20A;

    switch (context->kind_0F8) {
    case 1:
    case 2:
        camera_angles_copy_masked(&owner->position_038, &owner->rotation_044, 3);
        break;
    case 3:
        camera_angles_copy_masked(&owner->position_038, &owner->rotation_044, 1);
        break;
    case 4:
        camera_angles_copy_masked(&owner->position_038, &owner->rotation_044, 2);
        break;
    case 5:
        camera_angles_copy_masked(&owner->position_038, &owner->rotation_044, 4);
        break;
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    if (context->kind_0F8 == 0) {
        render_matrix_current_rotate_euler(&context->vector_034, 0);
        render_matrix_current_rotate_euler(&owner->rotation_044, 1);
        matrix_rotation_angles_yxz(0, &owner->rotation_044);
    }
    render_matrix_current_rotate_euler(&owner->vector_20C, 0);
    render_matrix_current_rotate_euler(&owner->rotation_044, 1);
    matrix_rotation_angles_zyx(0, owner->matrix_068);
    render_matrix_pop();

    output->x_00 = owner->scale_050.x;
    output->y_04 = owner->scale_050.y;
    if (owner->factor_05C != lbl_80348F80) {
        output->x_00 *= owner->factor_05C;
    }
    if (owner->factor_060 != lbl_80348F80) {
        output->y_04 *= owner->factor_060;
    }
    if (context->value_010 >= 0) {
        output->value_08 = pair_table_first_word(context->value_008, context->value_014, context->value_004);
    } else {
        output->value_08 = 0;
    }
    output->value_14 = (s8)((1.0f + owner->value_01C) * (f32)context->alpha_0F9);
    draw_context_push(record);
    render_set_clamped_wrap(0);
    effect_quad_draw_offset(output, &owner->position_038, &owner->rotation_044);

    if (context->flags_000 & 0x100) {
        putmodel_ex_draw_sprite_afterimages(owner, context);
        if ((context->flags_000 & 0x1000) || (context->flags_000 & 0x2000)) {
            if (context->counter_114 == 0) {
                node = arena_allocate_counted_list0(1, sizeof(PutmodelExDrawSpriteNode));
                if (node == 0) {
                    debug_print_compiled_out("eff_putmodelEx: Can't allocate memory.");
                }
                node->position_00 = owner->position_038;
                node->rotation_0C = owner->rotation_044;
                node->scale_18 = owner->scale_050;
                amount = context->factor_120 * (1.0f + owner->value_01C);
                node->value_24 = amount - 1.0f;
                node->value_28 = amount / (f32)context->limit_110;
                node->value_2C = context->value_014;
                node->value_2E = context->limit_110 + context->extra_112;
                node->timer_30 = owner->timer_18C;
                node->next_34 = owner->nodes_260;
                owner->nodes_260 = node;
                context->counter_114 = context->interval_116;
            } else {
                context->counter_114--;
            }
        }
    }

    if (owner->record_0E8 != 0) {
        owner->timer_18C += owner->step_190;
        if (lbl_80348F80 > owner->step_190) {
            if (lbl_80348F80 > owner->timer_18C) {
                owner->flag_198 = 1;
                owner->timer_18C = (f32)owner->record_0E8->count_04 - 1.0f;
            }
        } else {
            if (owner->timer_18C > (f32)owner->record_0E8->count_04 - 1.0f) {
                owner->flag_198 = 1;
                owner->timer_18C = lbl_80348F80;
            }
        }
    }
    draw_context_pop(0);
}
