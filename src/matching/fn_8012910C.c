typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ShipScriptedCameraAnim {
    void *tracks_00;
    u32 frame_count_04;
} ShipScriptedCameraAnim;

typedef struct ShipScriptedCameraController {
    u8 pad_00[0x44];
    Vec3f base_44;
} ShipScriptedCameraController;

typedef struct ShipScriptedCameraData {
    u8 pad_000[0x38];
    Vec3f offset_38;
    s32 rotation_44[3];
    u8 pad_050[0x98];
    ShipScriptedCameraAnim *anim_E8;
    u8 pad_0EC[0xDC];
    ShipScriptedCameraController *controller_1C8;
} ShipScriptedCameraData;

typedef struct ShipScriptedCameraObject {
    u8 pad_00[0x24];
    ShipScriptedCameraData *data_24;
} ShipScriptedCameraObject;

typedef struct ShipScriptedCameraCamera {
    ShipScriptedCameraObject *anchor_00;
    u8 pad_04[0x8];
    Vec3f eye_0C;
    s32 rotation_18[3];
    u8 pad_24[0xC];
    s16 kind_30;
    s16 mode_32;
    f32 far_34;
    u8 pad_38[0x4];
    f32 near_3C;
    s32 flags_40;
    u8 pad_44[0x8];
    f32 shake_4C;
    f32 shake_50;
    f32 shake_54;
    s32 value_58;
    f32 fov_5C;
    u8 pad_60[0x10];
} ShipScriptedCameraCamera;

typedef struct ShipScriptedCameraTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    ShipScriptedCameraCamera *camera_24;
} ShipScriptedCameraTask;

typedef struct ShipScriptedCameraScene {
    u8 pad_00[0x4];
    ShipScriptedCameraObject *actor_04;
    s32 mode_08;
} ShipScriptedCameraScene;

typedef struct ShipScriptedCameraRoot {
    u8 pad_00[0x24];
    ShipScriptedCameraScene *scene_24;
} ShipScriptedCameraRoot;

extern u8 camera_default_request[0x40];
extern ShipScriptedCameraRoot *ship_scene_camera;
extern f32 ship_battle_clock;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern u16 motion_sample_camera(ShipScriptedCameraAnim *anim, f32 frame, Vec3f *eye, Vec3f *target, s32 *arg4, s32 *arg5);
extern void render_matrix_set_identity(f32 matrix[4][4]);
extern void render_matrix_rotate_yxz(f32 matrix[4][4], s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(f32 matrix[4][4], Vec3f *source, Vec3f *destination);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], Vec3f *vector);
extern void ship_camera_forward_pose_history(Vec3f *destination, void *source, Vec3f *context);
extern s32 camera_submit_request(Vec3f *position, void *context, const void *input);

/* Scripted camera task: state 0 resets the camera block from camera_default_request
   (kind 1, mode 2, far 99999, near 100, fov 60); state 1 waits for the scene
   actor's animation and scene mode 1; state 2 samples the animation at the
   global clock wrapped into its frame count, places eye and target through
   the optional anchor's rotation and offset plus the actor controller base,
   and aims the camera. State 0xFF sets task flag 0x40. */
void ship_scripted_camera(ShipScriptedCameraTask *self)
{
    ShipScriptedCameraScene *scene;
    ShipScriptedCameraAnim *anim;
    ShipScriptedCameraObject *actor;
    f32 phase;
    f32 matrix[4][4];
    Vec3f sampled_eye;
    Vec3f sampled_target;
    Vec3f target;
    Vec3f delta;
    s32 arg5;
    s32 arg4;

    switch (self->state_19) {
    case 0:
    case 0xFE:
        words_copy_block(&self->camera_24->kind_30, camera_default_request, 0x40);
        self->camera_24->kind_30 = 1;
        self->camera_24->mode_32 = 2;
        self->camera_24->far_34 = 99999.0f;
        self->camera_24->near_3C = 100.0f;
        self->camera_24->flags_40 = 0;
        self->camera_24->shake_4C = 0.0f;
        self->camera_24->shake_50 = 0.0f;
        self->camera_24->shake_54 = 0.0f;
        self->camera_24->value_58 = 0;
        self->camera_24->fov_5C = 60.0f;
        self->state_19 = 1;
        break;
    case 1:
        scene = ship_scene_camera->scene_24;
        if (scene->actor_04 != 0 && scene->actor_04->data_24->anim_E8 != 0 && scene->mode_08 == 1) {
            self->state_19 = 2;
        }
        break;
    case 2:
        actor = ship_scene_camera->scene_24->actor_04;
        if (actor == 0 || ship_scene_camera->scene_24->mode_08 == 0) {
            self->state_19 = 1;
            break;
        }
        anim = actor->data_24->anim_E8;
        phase = (s32)ship_battle_clock % (s32)anim->frame_count_04;
        if (phase >= anim->frame_count_04) {
            phase -= anim->frame_count_04;
        } else if (phase < 0.0f) {
            phase += anim->frame_count_04;
        }
        motion_sample_camera(anim, phase, &sampled_eye, &sampled_target, &arg4, &arg5);
        if (self->camera_24->anchor_00 != 0) {
            render_matrix_set_identity(matrix);
            render_matrix_rotate_yxz(matrix, self->camera_24->anchor_00->data_24->rotation_44[0],
                        self->camera_24->anchor_00->data_24->rotation_44[1],
                        self->camera_24->anchor_00->data_24->rotation_44[2]);
            render_matrix_transform_point(matrix, &sampled_eye, &self->camera_24->eye_0C);
            render_matrix_transform_point(matrix, &sampled_target, &target);
            self->camera_24->eye_0C.x += self->camera_24->anchor_00->data_24->offset_38.x;
            self->camera_24->eye_0C.y += self->camera_24->anchor_00->data_24->offset_38.y;
            self->camera_24->eye_0C.z += self->camera_24->anchor_00->data_24->offset_38.z;
            {
                ShipScriptedCameraData *data = self->camera_24->anchor_00->data_24;

                target.x += data->offset_38.x;
                target.y += data->offset_38.y;
                target.z += data->offset_38.z;
            }
        } else {
            self->camera_24->eye_0C.x = sampled_eye.x;
            self->camera_24->eye_0C.y = sampled_eye.y;
            self->camera_24->eye_0C.z = sampled_eye.z;
            target.x = sampled_target.x;
            target.y = sampled_target.y;
            target.z = sampled_target.z;
        }
        self->camera_24->eye_0C.x += ship_scene_camera->scene_24->actor_04->data_24->controller_1C8->base_44.x;
        self->camera_24->eye_0C.y += ship_scene_camera->scene_24->actor_04->data_24->controller_1C8->base_44.y;
        self->camera_24->eye_0C.z += ship_scene_camera->scene_24->actor_04->data_24->controller_1C8->base_44.z;
        {
            ShipScriptedCameraController *controller = ship_scene_camera->scene_24->actor_04->data_24->controller_1C8;

            target.x += controller->base_44.x;
            target.y += controller->base_44.y;
            target.z += controller->base_44.z;
        }
        delta.x = target.x - self->camera_24->eye_0C.x;
        delta.y = target.y - self->camera_24->eye_0C.y;
        delta.z = target.z - self->camera_24->eye_0C.z;
        angle_pitch_and_yaw_of_vector(self->camera_24->rotation_18, &delta);
        ship_camera_forward_pose_history(&self->camera_24->eye_0C, &self->camera_24->fov_5C, &target);
        camera_submit_request(&self->camera_24->eye_0C, self->camera_24->rotation_18, &self->camera_24->kind_30);
        break;
    case 0xFF:
        self->flags_18 |= 0x40;
        break;
    }
}
