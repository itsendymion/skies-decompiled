typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct ShipContextBuildMatrixData {
    u8 pad_000[0x44];
    f32 field_044;
    f32 field_048;
    f32 field_04c;
    f32 field_050;
    f32 field_054;
    f32 field_058;
} ShipContextBuildMatrixData;

typedef struct ShipContextBuildMatrixContext {
    u8 pad_000[0x38];
    f32 position[3];
    s32 rotation[3];
    u8 pad_050[0x178];
    ShipContextBuildMatrixData *data_1c8;
} ShipContextBuildMatrixContext;

extern const f32 lbl_8034A8FC;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_copy(void *destination, void *source);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_get_translation(void *source, f32 *output);
extern void render_matrix_copy_current_out(void *destination);
extern void render_matrix_pop(void);

/* Loads `matrix` as the current matrix, applies the context's position and
   rotation (plus the optional offsets), and copies the resulting current
   matrix into `out_matrix` when it is non-null. */
void ship_context_build_matrix(void *matrix, ShipContextBuildMatrixContext *context,
                 f32 *position_offset, s32 *rotation_offset,
                 void *out_matrix)
{
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_copy(0, matrix);

    context->position[0] = context->data_1c8->field_044;
    context->position[1] = context->data_1c8->field_048;
    context->position[2] = context->data_1c8->field_04c;
    context->rotation[0] = (s32)(lbl_8034A8FC * context->data_1c8->field_050);
    context->rotation[1] = (s32)(lbl_8034A8FC * context->data_1c8->field_054);
    context->rotation[2] = (s32)(lbl_8034A8FC * context->data_1c8->field_058);

    if (position_offset != 0) {
        context->position[0] += position_offset[0];
        context->position[1] += position_offset[1];
        context->position[2] += position_offset[2];
    }

    render_matrix_translate(0, context->position[0], context->position[1],
                context->position[2]);
    render_matrix_rotate_yxz(0, context->rotation[0], context->rotation[1],
                context->rotation[2]);

    if (rotation_offset != 0) {
        render_matrix_rotate_yxz(0, rotation_offset[0], rotation_offset[1],
                    rotation_offset[2]);
    }

    render_matrix_get_translation(0, context->position);
    if (out_matrix != 0) {
        render_matrix_copy_current_out(out_matrix);
    }
    render_matrix_pop();
}
