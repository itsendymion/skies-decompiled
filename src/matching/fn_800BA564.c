typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct PutmodelExDrawModelVec {
    f32 x;
    f32 y;
    f32 z;
} PutmodelExDrawModelVec;

typedef struct PutmodelExDrawModelNode {
    PutmodelExDrawModelVec position_00;
    PutmodelExDrawModelVec rotation_0C;
    PutmodelExDrawModelVec scale_18;
    f32 value_24;
    f32 step_28;
    s16 frame_2C;
    s16 end_2E;
    f32 value_30;
    struct PutmodelExDrawModelNode *next_34;
} PutmodelExDrawModelNode;

typedef struct PutmodelExDrawModelResource {
    u8 pad_00[0x4];
    u32 field_04;
} PutmodelExDrawModelResource;

typedef struct PutmodelExDrawModelOwner {
    u8 pad_000[0x1C];
    f32 field_1C;
    u8 pad_020[0x18];
    PutmodelExDrawModelVec position_38;
    PutmodelExDrawModelVec rotation_44;
    PutmodelExDrawModelVec scale_50;
    u8 pad_05C[0xC];
    u8 matrix_68[0x30];
    u8 pad_098[0x68];
    PutmodelExDrawModelResource *resource_100;
    u8 pad_104[0x88];
    f32 field_18C;
    u8 pad_190[0x7C];
    u8 matrix_20C[0x30];
    u8 pad_23C[0x24];
    PutmodelExDrawModelNode *nodes_260;
} PutmodelExDrawModelOwner;

typedef struct PutmodelExDrawModelContext {
    u32 flags_00;
    u32 field_04;
    void *frames_08;
    u8 pad_0C[0x4];
    s32 field_10;
    s32 frame_14;
    u8 pad_18[0x1C];
    PutmodelExDrawModelVec offset_34;
    u8 pad_40[0xB8];
    s8 mode_F8;
    u8 pad_F9[0x17];
    s16 limit_110;
    s16 extra_112;
    s16 wait_114;
    s16 interval_116;
    u8 pad_118[0x8];
    f32 scale_120;
} PutmodelExDrawModelContext;

extern char putmodel_ex_draw_model_message[];

extern void camera_angles_copy_masked(PutmodelExDrawModelVec *position, PutmodelExDrawModelVec *rotation, s32 mode);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 mode);
extern void render_matrix_current_rotate_euler(PutmodelExDrawModelVec *vector, s32 mode);
extern void matrix_rotation_angles_yxz(s32 mode, PutmodelExDrawModelVec *rotation);
extern void matrix_rotation_angles_zyx(s32 mode, void *matrix);
extern void render_matrix_pop(void);
extern s32 pair_table_first_word(void *frames, s32 index, s32 count);
extern void putmodel_ex_draw_afterimages(PutmodelExDrawModelOwner *owner, PutmodelExDrawModelContext *context);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void debug_print_compiled_out(char *format, ...);
extern void effect_object_draw_offset(PutmodelExDrawModelOwner *owner, s32 frame, u32 resource);

void putmodel_ex_draw_model(PutmodelExDrawModelOwner *owner, PutmodelExDrawModelContext *context)
{
    PutmodelExDrawModelNode *node;
    f32 saved;
    f32 scaled;
    u32 resource;

    switch (context->mode_F8) {
    case 1:
    case 2:
        camera_angles_copy_masked(&owner->position_38, &owner->rotation_44, 3);
        break;
    case 3:
        camera_angles_copy_masked(&owner->position_38, &owner->rotation_44, 1);
        break;
    case 4:
        camera_angles_copy_masked(&owner->position_38, &owner->rotation_44, 2);
        break;
    case 5:
        camera_angles_copy_masked(&owner->position_38, &owner->rotation_44, 4);
        break;
    }
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    if (context->mode_F8 == 0) {
        render_matrix_current_rotate_euler(&context->offset_34, 0);
        render_matrix_current_rotate_euler(&owner->rotation_44, 1);
        matrix_rotation_angles_yxz(0, &owner->rotation_44);
    }
    render_matrix_current_rotate_euler((PutmodelExDrawModelVec *)owner->matrix_20C, 0);
    render_matrix_current_rotate_euler(&owner->rotation_44, 1);
    matrix_rotation_angles_zyx(0, owner->matrix_68);
    render_matrix_pop();
    context->frame_14 = pair_table_first_word(context->frames_08, context->frame_14, context->field_04);
    if (context->flags_00 & 0x100) {
        saved = owner->field_18C;
        putmodel_ex_draw_afterimages(owner, context);
        owner->field_18C = saved;
        if ((context->flags_00 & 0x1000) || (context->flags_00 & 0x2000)) {
            if (context->wait_114 == 0) {
                node = arena_allocate_counted_list0(1, 0x38);
                if (node == 0) {
                    debug_print_compiled_out(putmodel_ex_draw_model_message);
                }
                node->position_00 = owner->position_38;
                node->rotation_0C = owner->rotation_44;
                node->scale_18 = owner->scale_50;
                scaled = context->scale_120 * (1.0f + owner->field_1C);
                node->value_24 = scaled - 1.0f;
                node->step_28 = scaled / (f32)context->limit_110;
                node->frame_2C = context->frame_14;
                node->end_2E = context->limit_110 + context->extra_112;
                node->value_30 = owner->field_18C;
                node->next_34 = owner->nodes_260;
                owner->nodes_260 = node;
                context->wait_114 = context->interval_116;
            } else {
                context->wait_114--;
            }
        }
    }
    if (owner->resource_100 != 0) {
        resource = owner->resource_100->field_04;
    } else {
        resource = 0;
    }
    if (context->field_10 >= 0) {
        effect_object_draw_offset(owner, context->frame_14, resource);
    } else {
        effect_object_draw_offset(owner, 0, resource);
    }
}
