typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCameraApplyViewWithShakeVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleCameraApplyViewWithShakeVec3;

typedef struct BattleCameraApplyViewWithShakeCamera {
    BattleCameraApplyViewWithShakeVec3 position_00;
    BattleCameraApplyViewWithShakeVec3 direction_0C;
    s16 angle_18;
    u8 pad_1A[6];
    BattleCameraApplyViewWithShakeVec3 eye_20;
    s32 yaw_2C;
    s32 pitch_30;
    s32 roll_34;
    BattleCameraApplyViewWithShakeVec3 target_38;
} BattleCameraApplyViewWithShakeCamera;

typedef struct BattleCameraApplyViewWithShakeShake {
    u8 pad_00[0x4C];
    BattleCameraApplyViewWithShakeVec3 eye_4C;
    BattleCameraApplyViewWithShakeVec3 target_58;
    s32 angles_64[3];
    BattleCameraApplyViewWithShakeVec3 offset_70;
    f32 yaw_7C;
    f32 pitch_80;
} BattleCameraApplyViewWithShakeShake;

extern BattleCameraApplyViewWithShakeShake battle_camera_globals;
extern const f32 lbl_80348238;

extern void battle_vector_copy(BattleCameraApplyViewWithShakeVec3 *source, BattleCameraApplyViewWithShakeVec3 *destination);
extern void battle_vector_copy_words(s32 *source, s32 *destination);
extern void rotation_turn_fixed_vector(BattleCameraApplyViewWithShakeVec3 *destination, const s32 *rotation);
extern void rotation_turn_fixed_pair(BattleCameraApplyViewWithShakeVec3 *destination_a, BattleCameraApplyViewWithShakeVec3 *destination_b, const s32 *rotation);
extern s32 camera_negated_angle_between(const BattleCameraApplyViewWithShakeVec3 *direction, const BattleCameraApplyViewWithShakeVec3 *source);
extern void camera_reset_view_from_eye(BattleCameraApplyViewWithShakeCamera *camera);
extern void render_matrix_copy_current_out(void *matrix);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void *memset(void *destination, int value, u32 size);

void battle_camera_apply_view_with_shake(BattleCameraApplyViewWithShakeCamera *camera, void *matrix)
{
    BattleCameraApplyViewWithShakeVec3 axes[2];
    BattleCameraApplyViewWithShakeVec3 eye;
    s32 rotation[3];

    battle_vector_copy(&camera->eye_20, &eye);
    eye.x += battle_camera_globals.offset_70.x;
    eye.y += battle_camera_globals.offset_70.y;
    eye.z += battle_camera_globals.offset_70.z;
    battle_vector_copy(&eye, &battle_camera_globals.eye_4C);
    battle_vector_copy(&camera->target_38, &battle_camera_globals.target_58);
    rotation[0] = camera->yaw_2C;
    rotation[1] = camera->pitch_30;
    rotation[2] = camera->roll_34;
    rotation[0] -= (s32)(lbl_80348238 * battle_camera_globals.yaw_7C);
    rotation[1] -= (s32)(lbl_80348238 * battle_camera_globals.pitch_80);
    battle_vector_copy_words(rotation, battle_camera_globals.angles_64);
    camera->position_00.x = eye.x;
    camera->position_00.y = eye.y;
    camera->position_00.z = eye.z;
    rotation_turn_fixed_vector(&camera->direction_0C, rotation);
    rotation_turn_fixed_pair(&axes[0], &axes[1], rotation);
    camera->angle_18 = camera_negated_angle_between(&axes[0], &axes[1]);
    camera->direction_0C.x = -camera->direction_0C.x;
    camera->direction_0C.y = -camera->direction_0C.y;
    camera->direction_0C.z = -camera->direction_0C.z;
    camera_reset_view_from_eye(camera);
    render_matrix_copy_current_out(matrix);
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    memset(&battle_camera_globals.offset_70, 0, 0xC);
    memset(&battle_camera_globals.yaw_7C, 0, 0xC);
}
