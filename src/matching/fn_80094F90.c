typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f80094F90 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f80094F90;

typedef struct GazeObject80094F90 {
    u8 pad_000[0x38];
    Vec3f80094F90 position_038;
    s32 rotation_044[3];
    u8 pad_050[0x64];
    Vec3f80094F90 offset_0B4;
    s32 offset_rotation_0C0[3];
    u8 pad_0CC[0xA0];
    s16 attached_16C;
    u8 pad_16E[0x0C];
    u16 id_17A;
    u8 pad_17C[0x5C];
    struct GazeLink80094F90 *link_1D8;
} GazeObject80094F90;

typedef struct GazeLink80094F90 {
    u8 pad_00[0x08];
    GazeObject80094F90 *target_08;
} GazeLink80094F90;

typedef struct GazeResource80094F90 {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    GazeObject80094F90 *object_24;
} GazeResource80094F90;

typedef struct Camera80094F90 {
    u8 pad_00[0xE8];
    u32 gaze_id_E8;
    GazeResource80094F90 *gaze_EC;
} Camera80094F90;

extern GazeResource80094F90 *field_record_spawned_object(u32 id);
extern s32 actor_has_script_target(GazeObject80094F90 *object);
extern void debug_print_compiled_out(char *format, ...);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3f80094F90 *input, Vec3f80094F90 *output);

void camera_gaze_point(Vec3f80094F90 *out, Camera80094F90 *camera)
{
    Vec3f80094F90 origin = { 0.0f, 0.0f, 0.0f };
    f32 matrix[4][4];
    GazeResource80094F90 *gaze;
    GazeObject80094F90 *object;
    GazeLink80094F90 *link;

    gaze = camera->gaze_EC;
    if (gaze != 0) {
        if ((gaze->flags_18 & 0x40) != 0) {
            debug_print_compiled_out("Cam Gaze %d Delete", camera->gaze_id_E8);
            camera->gaze_EC = 0;
            return;
        }
        if (gaze->object_24->id_17A != camera->gaze_id_E8) {
            camera->gaze_EC = field_record_spawned_object(camera->gaze_id_E8);
        }
    } else {
        camera->gaze_EC = field_record_spawned_object(camera->gaze_id_E8);
    }
    if (camera->gaze_EC != 0) {
        object = camera->gaze_EC->object_24;
        if (actor_has_script_target(object) != 0 && object->link_1D8 != 0 && object->link_1D8->target_08 != 0) {
            object = object->link_1D8->target_08;
        }
        if (object->attached_16C != 0) {
            render_matrix_set_identity(matrix);
            render_matrix_translate(matrix, object->position_038.x, object->position_038.y, object->position_038.z);
            render_matrix_rotate_yxz(matrix, object->rotation_044[0], object->rotation_044[1], object->rotation_044[2]);
            render_matrix_translate(matrix, object->offset_0B4.x, object->offset_0B4.y, object->offset_0B4.z);
            render_matrix_rotate_yxz(matrix, object->offset_rotation_0C0[0], object->offset_rotation_0C0[1], object->offset_rotation_0C0[2]);
            render_matrix_transform_point(matrix, &origin, out);
        } else {
            out->x = object->position_038.x;
            out->y = object->position_038.y;
            out->z = object->position_038.z;
        }
    }
}
