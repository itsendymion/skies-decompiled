typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct ShipObjectScreenExtentVec3f {
    f32 x;
    f32 y;
    f32 z;
} ShipObjectScreenExtentVec3f;

typedef f32 Fn801222A8Matrix[4][4];

typedef struct ShipObjectScreenExtentInput {
    char pad_00[0x38];
    ShipObjectScreenExtentVec3f bounds_38;
} ShipObjectScreenExtentInput;

typedef struct ShipObjectScreenExtentOutput {
    char pad_00[0x14];
    f32 x_14;
    f32 y_18;
    f32 z_1C;
} ShipObjectScreenExtentOutput;

extern f32 projection_state[];

extern void render_matrix_copy_current_out(Fn801222A8Matrix matrix);
extern void render_matrix_transform_direction(Fn801222A8Matrix matrix, const ShipObjectScreenExtentVec3f *source, ShipObjectScreenExtentVec3f *destination);
extern void render_matrix_get_translation(Fn801222A8Matrix matrix, ShipObjectScreenExtentVec3f *translation);

void ship_object_screen_extent(ShipObjectScreenExtentOutput *output, ShipObjectScreenExtentInput *input)
{
    Fn801222A8Matrix matrix;
    ShipObjectScreenExtentVec3f projected;
    ShipObjectScreenExtentVec3f translation;
    ShipObjectScreenExtentVec3f *bounds = &input->bounds_38;
    f32 scale = projection_state[3];
    f32 ratio;
    f32 spread;
    f64 amount;

    render_matrix_copy_current_out(matrix);
    render_matrix_transform_direction(matrix, bounds, &projected);
    render_matrix_get_translation(matrix, &translation);
    projected.x += translation.x;
    projected.y += translation.y;
    projected.z += translation.z;
    ratio = 1.0f / projected.z;
    spread = 1.0f / (projection_state[6] * (ratio * projection_state[8]));
    output->x_14 = bounds->x;
    output->z_1C = bounds->z;
    amount = __fabs(-scale * spread);
    output->y_18 = bounds->y + amount;
}
