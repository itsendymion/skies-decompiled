typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraLookModeEnterRequest {
    u8 mode_00;
    u8 flag_01;
    s16 value_02;
    u8 pad_04[0x0C];
    f32 speed_10;
    f32 height_14;
    f32 scale_18;
    u8 pad_1C[0x24];
    s32 rotation_40[3];
    u8 pad_4C[0x24];
} CameraLookModeEnterRequest;

typedef struct CameraLookModeEnterGate {
    s16 value_00;
    s16 flags_02;
    u8 pad_04[0x32C];
} CameraLookModeEnterGate;

typedef struct CameraLookModeEnterFlags {
    u8 pad_00[0x84];
    u32 flags_84;
} CameraLookModeEnterFlags;

typedef struct CameraLookModeEnterRoute {
    u8 pad_000[0x44];
    Vec3f rotation_44;
    u8 pad_050[0x188];
    struct CameraLookModeEnterLink *link_1D8;
} CameraLookModeEnterRoute;

typedef struct CameraLookModeEnterLink {
    u8 pad_00[8];
    CameraLookModeEnterRoute *target_08;
} CameraLookModeEnterLink;

extern s16 field_camera_init_state;
extern CameraLookModeEnterGate field_camera_state;
extern CameraLookModeEnterFlags event_flag_bits;
extern s32 encounter_scheduler_state;
extern CameraLookModeEnterRoute *player_actor;
extern s32 player_script_held;
extern CameraLookModeEnterRequest camera_request;
extern const f32 lbl_80348B58;
extern const f32 lbl_80348B84;

extern s32 actor_has_script_target(CameraLookModeEnterRoute *route);
extern void rotation_turn_fixed_pair_reversed(Vec3f *forward, Vec3f *up, Vec3f *rotation);
extern void rotation_along_direction_with_roll(s32 rotation[3], const Vec3f *direction, const Vec3f *source);
extern f32 player_variant_camera_value(void);

s32 camera_look_mode_enter(void) {
    CameraLookModeEnterRoute *route;
    s32 result = 0;
    f32 height;
    Vec3f forward;
    Vec3f up;
    s32 rotation[3];

    if (field_camera_init_state == 2) {
        if (field_camera_state.value_00 == 1 || field_camera_state.value_00 == 9) {
            if ((event_flag_bits.flags_84 & 0x80000000) == 0 && (field_camera_state.flags_02 & 8) == 0 &&
                encounter_scheduler_state == 0 && actor_has_script_target(player_actor) == 0 && player_script_held == 0) {
                camera_request.mode_00 = 0xC;
                camera_request.value_02 = 0;
                camera_request.flag_01 = 0;
                if (player_actor != 0) {
                    route = player_actor;
                    if (actor_has_script_target(route) != 0 && route->link_1D8 != 0 && route->link_1D8->target_08 != 0) {
                        route = route->link_1D8->target_08;
                    }
                    rotation_turn_fixed_pair_reversed(&forward, &up, &route->rotation_44);
                }
                rotation_along_direction_with_roll(rotation, &forward, &up);
                camera_request.value_02 |= 0x4000;
                camera_request.rotation_40[0] = rotation[0];
                camera_request.rotation_40[1] = rotation[1];
                camera_request.rotation_40[2] = rotation[2];
                height = player_variant_camera_value();
                camera_request.value_02 |= 4;
                camera_request.speed_10 = lbl_80348B58;
                camera_request.height_14 = height;
                camera_request.scale_18 = lbl_80348B84;
                camera_request.flag_01 &= ~1;
                result = 1;
            }
        }
    }
    return result;
}
