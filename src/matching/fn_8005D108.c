typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BattleCameraMode1OrbitFromParamsVec3;

typedef struct BattleCameraMode1OrbitFromParamsSettings {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 start_14;
    u8 pad_16[0x02];
    s16 duration_18;
    u8 pad_1A[0x02];
    BattleCameraMode1OrbitFromParamsVec3 origin_1C;
    BattleCameraMode1OrbitFromParamsVec3 offset_28;
    BattleCameraMode1OrbitFromParamsVec3 target_34;
    BattleCameraMode1OrbitFromParamsVec3 shift_40;
    f32 angle_4C;
    u8 pad_50[0x18];
    u8 path_68[0x0C];
    f32 angle_step_74;
} BattleCameraMode1OrbitFromParamsSettings;

typedef struct BattleCameraMode1OrbitFromParamsRecord {
    s8 kind_00;
} BattleCameraMode1OrbitFromParamsRecord;

typedef struct BattleCameraMode1OrbitFromParamsModel {
    u8 pad_00[0x4C];
    BattleCameraMode1OrbitFromParamsRecord *record_4C;
} BattleCameraMode1OrbitFromParamsModel;

typedef struct BattleCameraMode1OrbitFromParamsObject {
    u8 pad_00[0x24];
    BattleCameraMode1OrbitFromParamsModel *payload_24;
} BattleCameraMode1OrbitFromParamsObject;

typedef struct BattleCameraMode1OrbitFromParamsTask {
    u8 pad_00[0x20];
    BattleCameraMode1OrbitFromParamsVec3 output_20;
    BattleCameraMode1OrbitFromParamsVec3 context_2C;
    BattleCameraMode1OrbitFromParamsVec3 position_38;
    u8 pad_44[0x2C];
    s16 frame_70;
    s16 state_72;
    u8 pad_74[0x04];
    BattleCameraMode1OrbitFromParamsObject *object_78;
    void *handle_7C;
    f32 start_80;
    f32 end_84;
    f32 distance_88;
    f32 distance_step_8C;
    f32 angle_90;
    f32 height_step_94;
    f32 angle_step_98;
    u8 pad_9C[0x10];
    f32 depth_step_AC;
    u8 pad_B0[0x04];
    BattleCameraMode1OrbitFromParamsSettings *settings_B4;
} BattleCameraMode1OrbitFromParamsTask;

extern BattleCameraMode1OrbitFromParamsVec3 battle_orbit_camera_origin;
extern f32 lbl_8034886C;

extern void battle_camera_install_body(s32 selector, void *object);
extern f32 battle_distance_xz(BattleCameraMode1OrbitFromParamsVec3 *origin, BattleCameraMode1OrbitFromParamsVec3 *point);
extern void battle_object_copy_position_1c(BattleCameraMode1OrbitFromParamsObject *object, BattleCameraMode1OrbitFromParamsVec3 *result);
extern s32 game_rand(void);
extern void battle_character_scaled_position(f32 angle, f32 distance, BattleCameraMode1OrbitFromParamsVec3 *output, s32 kind);
extern void battle_point_transform_optional(void *path, BattleCameraMode1OrbitFromParamsVec3 *position, void *handle);
extern void battle_object_local_to_world(BattleCameraMode1OrbitFromParamsVec3 *input, BattleCameraMode1OrbitFromParamsVec3 *output, BattleCameraMode1OrbitFromParamsObject *object);
extern void direction_angles_from_a_to_b(BattleCameraMode1OrbitFromParamsVec3 *context, BattleCameraMode1OrbitFromParamsVec3 *previous, BattleCameraMode1OrbitFromParamsVec3 *current);

void battle_camera_mode1_orbit_from_params(BattleCameraMode1OrbitFromParamsTask *task)
{
    BattleCameraMode1OrbitFromParamsRecord *record;
    BattleCameraMode1OrbitFromParamsSettings *settings;
    BattleCameraMode1OrbitFromParamsVec3 origin;
    BattleCameraMode1OrbitFromParamsVec3 probe;

    origin = battle_orbit_camera_origin;
    record = task->object_78->payload_24->record_4C;
    switch (task->state_72) {
    case 0:
        if (task->frame_70 < task->settings_B4->start_14) {
            return;
        }
        battle_camera_install_body(1, task);
        task->start_80 = battle_distance_xz(&origin, &task->settings_B4->origin_1C);
        if (task->settings_B4->flags_10 & 0x40000) {
            task->end_84 = battle_distance_xz(&origin, &task->settings_B4->target_34);
            task->distance_step_8C = (task->end_84 - task->start_80) / (f32)task->settings_B4->duration_18;
        }
        settings = task->settings_B4;
        if (settings->flags_10 & 0x4000) {
            task->height_step_94 = (settings->target_34.y - settings->origin_1C.y) / (f32)settings->duration_18;
        }
        settings = task->settings_B4;
        if (settings->flags_10 & 0x20000) {
            task->depth_step_AC = (settings->shift_40.y - settings->offset_28.y) / (f32)settings->duration_18;
            battle_object_copy_position_1c(task->object_78, &probe);
            task->position_38.x = probe.x;
            task->position_38.z = probe.z;
            task->position_38.y = task->settings_B4->offset_28.y;
        }
        if (task->settings_B4->angle_4C != lbl_8034886C) {
            task->angle_90 = task->settings_B4->angle_4C;
        }
        task->angle_step_98 = task->settings_B4->angle_step_74;
        if ((task->settings_B4->flags_10 & 0x2000) && game_rand() % 2 != 0) {
            task->angle_step_98 = -1.0f * task->settings_B4->angle_step_74;
        }
        task->distance_88 = task->start_80;
        task->state_72 = 1;
        /* fall through */
    case 1:
        battle_character_scaled_position(task->angle_90, task->distance_88, &task->output_20, record->kind_00);
        task->output_20.y = task->settings_B4->origin_1C.y;
        if (task->settings_B4->flags_10 & 0x4000) {
            task->output_20.y = task->height_step_94 * (f32)(task->frame_70 - task->settings_B4->start_14) + task->output_20.y;
        }
        settings = task->settings_B4;
        if ((settings->flags_10 & 0x80000) && task->handle_7C != 0) {
            battle_point_transform_optional(settings->path_68, &task->position_38, task->handle_7C);
        } else if (settings->flags_10 & 0x20000) {
            if (task->frame_70 < settings->start_14 + settings->duration_18) {
                task->position_38.y += task->depth_step_AC;
            }
        } else {
            battle_object_local_to_world(&settings->offset_28, &task->position_38, task->object_78);
            battle_object_copy_position_1c(task->object_78, &probe);
            task->position_38.x = probe.x;
            task->position_38.z = probe.z;
        }
        direction_angles_from_a_to_b(&task->context_2C, &task->position_38, &task->output_20);
        settings = task->settings_B4;
        if (task->frame_70 < settings->start_14 + settings->duration_18 && (settings->flags_10 & 0x40000)) {
            task->distance_88 += task->distance_step_8C;
        }
        task->angle_90 += task->angle_step_98;
        break;
    default:
        break;
    }
}
