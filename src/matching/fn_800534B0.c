typedef signed short s16;
typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraActionTrackToPartnerResource {
    s8 kind_00;
    u8 pad_01[3];
    s8 kind_04;
    u8 pad_05[0x10B];
    Vec3f angles_110;
} BattleCameraActionTrackToPartnerResource;

typedef struct BattleCameraActionTrackToPartnerInner {
    u8 pad_00[0x1C];
    Vec3f position_1C;
    u8 pad_28[0x04];
    u32 angle_2C;
    u8 pad_30[0x1C];
    BattleCameraActionTrackToPartnerResource *resource_4C;
} BattleCameraActionTrackToPartnerInner;

typedef struct BattleCameraActionTrackToPartnerRoot {
    u8 pad_00[0x24];
    BattleCameraActionTrackToPartnerInner *inner_24;
} BattleCameraActionTrackToPartnerRoot;

typedef struct BattleCameraActionTrackToPartnerState {
    u8 pad_00[0x18];
    s16 start_18;
    u8 pad_1A[0x04];
    s16 end_1E;
    s16 count_20;
    u8 pad_22[0x156];
} BattleCameraActionTrackToPartnerState;

typedef struct BattleCameraActionTrackToPartnerWork {
    u8 pad_00[0x20];
    Vec3f position_20;
    Vec3f direction_2C;
    Vec3f target_38;
    u8 pad_44[0x24];
    u32 flags_68;
    u32 flags_6C;
    s16 frame_70;
    u8 pad_72[0x02];
    BattleCameraActionTrackToPartnerRoot *root_74;
    u8 pad_78[0x38];
    f32 speed_B0;
    f32 speed_B4;
    f32 speed_B8;
    u8 pad_BC[0x1C];
    f32 height_D8;
    f32 height_delta_DC;
    u8 pad_E0[0x04];
    f32 height_E4;
    u8 pad_E8[0x18];
    Vec3f position_100;
    s16 state_10C;
    s16 mode_10E;
    u8 pad_110[0x68];
    BattleCameraActionTrackToPartnerState *state_178;
} BattleCameraActionTrackToPartnerWork;

extern const f32 lbl_80348748;
extern const f32 lbl_803487C8;

extern void *battle_character_resolve_partner(void *object);
extern void battle_character_scaled_position(Vec3f *current, int kind, f32 value, f32 scale);
extern void battle_character_last_node_position(void *source, Vec3f *position);
extern void battle_camera_install_body(int selector, void *object);
extern void battle_vector_subtract(Vec3f *first, Vec3f *second, Vec3f *difference);
extern int vec3_step_toward_target(Vec3f *current, Vec3f *target, Vec3f *delta);
extern f32 u16_scale_to_float_wrapped(u32 value);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void direction_angles_from_a_to_b(s32 *angles, Vec3f *previous, Vec3f *current);
extern f32 battle_camera_height_offset(BattleCameraActionTrackToPartnerWork *work);
extern s32 game_rand(void);
extern void battle_characters_set_fade_near_eye(u8 first, int second);
extern void battle_character_unfade(int index, int mode);

void battle_camera_action_track_to_partner(BattleCameraActionTrackToPartnerWork *work)
{
    BattleCameraActionTrackToPartnerInner *inner = work->root_74->inner_24;
    BattleCameraActionTrackToPartnerRoot *root = work->root_74;
    BattleCameraActionTrackToPartnerRoot *resolved;
    BattleCameraActionTrackToPartnerResource *resource;
    s32 angles[3];
    f32 value;

    resource = inner->resource_4C;
    resolved = battle_character_resolve_partner(root);

    if (root == resolved && work->mode_10E == 0) {
        if ((game_rand() % 2) != 0) {
            work->mode_10E = 10;
        } else {
            work->mode_10E = 15;
        }
    }

    switch (work->mode_10E) {
    case 0:
        if (work->frame_70 < work->state_178->start_18) {
            break;
        }
        battle_camera_install_body(1, work);
        battle_vector_copy(&root->inner_24->position_1C, &work->target_38);
        battle_character_last_node_position(resolved, &work->position_100);
        battle_vector_subtract(&work->target_38, &work->position_100,
                    (Vec3f *)&work->speed_B0);
        if (work->state_178->count_20 != 0) {
            work->speed_B0 /= work->state_178->count_20;
            work->speed_B4 /= work->state_178->count_20;
            work->speed_B8 /= work->state_178->count_20;
        }
        direction_angles_from_a_to_b(angles, &work->position_100, &resource->angles_110);
        value = u16_scale_to_float_wrapped(angles[1]);
        value += lbl_803487C8;
        work->height_E4 = u16_scale_to_float_wrapped(work->root_74->inner_24->angle_2C);
        work->height_D8 = value - work->height_E4;
        battle_character_scaled_position(&work->position_20, resource->kind_00,
                    work->height_D8, lbl_80348748);
        work->position_20.y += battle_camera_height_offset(work);
        work->mode_10E = 1;
        work->state_10C = work->state_178->end_1E;
    case 1:
        u16_scale_to_float_wrapped(root->inner_24->angle_2C);
        if (work->state_10C != 0) {
            battle_vector_copy(&root->inner_24->position_1C, &work->target_38);
            battle_vector_subtract(&work->target_38, &work->position_100,
                        (Vec3f *)&work->speed_B0);
            work->speed_B0 /= work->state_178->count_20;
            work->speed_B4 /= work->state_178->count_20;
            work->speed_B8 /= work->state_178->count_20;
            work->state_10C--;
        } else if (vec3_step_toward_target(&work->target_38, &work->position_100,
                               (Vec3f *)&work->speed_B0)) {
            work->mode_10E = 2;
        }
        battle_character_scaled_position(&work->position_20, resource->kind_00,
                    work->height_D8, lbl_80348748);
        work->position_20.y += battle_camera_height_offset(work);
        direction_angles_from_a_to_b((s32 *)&work->direction_2C, &work->target_38,
                    &work->position_20);
        battle_characters_set_fade_near_eye((u8)resource->kind_00, (u8)resource->kind_04);
        battle_character_unfade(resource->kind_00, 0);
        battle_character_unfade(resource->kind_04, 0);
        break;
    case 15:
        battle_camera_install_body(1, work);
        work->position_100.z = lbl_80348748;
        work->position_100.y = lbl_80348748;
        work->position_100.x = lbl_80348748;
        work->mode_10E = 2;
    case 2:
        u16_scale_to_float_wrapped(root->inner_24->angle_2C);
        direction_angles_from_a_to_b(angles, &work->position_100,
                    &work->root_74->inner_24->position_1C);
        value = u16_scale_to_float_wrapped(angles[1]);
        value += lbl_803487C8;
        work->height_E4 = u16_scale_to_float_wrapped(work->root_74->inner_24->angle_2C);
        work->height_D8 = value - work->height_E4;
        battle_character_scaled_position(&work->position_20, resource->kind_00,
                    work->height_D8, lbl_80348748);
        work->position_20.y += battle_camera_height_offset(work);
        direction_angles_from_a_to_b((s32 *)&work->direction_2C, &work->target_38,
                    &work->position_20);
        battle_characters_set_fade_near_eye((u8)resource->kind_00, (u8)resource->kind_04);
        battle_character_unfade(resource->kind_00, 0);
        battle_character_unfade(resource->kind_04, 0);
        break;
    case 10:
        battle_camera_install_body(1, work);
        work->mode_10E = 11;
    case 11:
        battle_character_scaled_position(&work->position_20,
                    root->inner_24->resource_4C->kind_00,
                    lbl_80348748, lbl_80348748);
        battle_character_last_node_position(root, &work->target_38);
        direction_angles_from_a_to_b((s32 *)&work->direction_2C, &work->target_38,
                    &work->position_20);
        battle_characters_set_fade_near_eye((u8)resource->kind_00, -1);
        break;
    default:
        break;
    }
}
