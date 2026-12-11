typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleModelReferenceDrawObject {
    void *resource_00;
    u8 pad_04[0x18];
    f32 position_1c[3];
    s32 rotation_28[3];
    f32 scale_34[3];
    u8 pad_40[4];
    u8 mode_44;
} BattleModelReferenceDrawObject;

extern void *battle_secondary_render_flags;
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_pop(void);
extern void render_command_run_00000040(void *resource, void *global);
extern void render_command_run_00000080(void *resource, void *global);
extern void render_command_run_00000010(void *resource, void *global);
extern void render_command_run_00000020(void *resource, void *global);

void battle_model_reference_draw(BattleModelReferenceDrawObject *object)
{
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, object->position_1c[0], object->position_1c[1],
                object->position_1c[2]);
    angle_x = (s32)(182.04445f * (f32)object->rotation_28[0]);
    angle_y = (s32)(182.04445f * (f32)object->rotation_28[1]);
    angle_z = (s32)(182.04445f * (f32)object->rotation_28[2]);
    render_matrix_rotate_zyx(0, angle_x, angle_y, angle_z);
    render_matrix_scale(0, object->scale_34[0], object->scale_34[1],
                object->scale_34[2]);

    if (object->resource_00 != 0) {
        switch (object->mode_44) {
        case 2:
            render_command_run_00000040(object->resource_00, battle_secondary_render_flags);
            break;
        case 4:
            render_command_run_00000080(object->resource_00, battle_secondary_render_flags);
            break;
        case 1:
            render_command_run_00000010(object->resource_00, battle_secondary_render_flags);
            break;
        case 0:
            render_command_run_00000020(object->resource_00, battle_secondary_render_flags);
            break;
        }
    }

    render_matrix_pop();
}
