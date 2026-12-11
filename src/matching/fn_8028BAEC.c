typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct RenderCameraLookThroughEmitter {
    Vec3 origin_00;
    Vec3 offset_0C;
    s16 angle_18;
    s16 sound_1A;
    u32 mode_1C;
} RenderCameraLookThroughEmitter;

extern f32 camera_up_vector[];

extern void render_camera_build_view_matrix(RenderCameraLookThroughEmitter *emitter, Vec3 *position, f32 *matrix);
extern void render_camera_roll_view(s32 angle);
extern void view_set_field_of_view(s32 sound);

/* The emitter record never overlaps the stack position: the __restrict contract lets the
 * compiler read all three components before the first stack store (retail shape). */
void render_camera_look_through(RenderCameraLookThroughEmitter *__restrict emitter)
{
    Vec3 position;

    if (emitter->mode_1C == 2) {
        position.x = emitter->offset_0C.x;
        position.y = emitter->offset_0C.y;
        position.z = emitter->offset_0C.z;
    } else {
        position.x = emitter->origin_00.x + emitter->offset_0C.x;
        position.y = emitter->origin_00.y + emitter->offset_0C.y;
        position.z = emitter->origin_00.z + emitter->offset_0C.z;
    }
    render_camera_build_view_matrix(emitter, &position, camera_up_vector);
    render_camera_roll_view(emitter->angle_18);
    view_set_field_of_view(emitter->sound_1A);
}
