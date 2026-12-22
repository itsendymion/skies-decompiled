typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern f64 __fabs(f64);

typedef struct FollowerPlaceBesideShipVec {
    f32 x;
    f32 y;
    f32 z;
} FollowerPlaceBesideShipVec;

typedef struct FollowerPlaceBesideShipPlacement {
    FollowerPlaceBesideShipVec position;
    s32 rotation[3];
    f32 speed_50;
    f32 step_54;
    f32 reach_58;
} FollowerPlaceBesideShipPlacement;

typedef struct FollowerPlaceBesideShipList {
    s32 count_00;
    u8 pad_04[0x8];
    u32 value_0C;
} FollowerPlaceBesideShipList;

typedef struct FollowerPlaceBesideShipTables {
    s32 count_00;
    u32 *entries_04[3];
} FollowerPlaceBesideShipTables;

typedef struct FollowerPlaceBesideShipConfig {
    u8 pad_00[0x10];
    FollowerPlaceBesideShipList *list_10;
    FollowerPlaceBesideShipTables *tables_14;
} FollowerPlaceBesideShipConfig;

typedef struct FollowerPlaceBesideShipMover {
    u8 pad_00[0x178];
    s32 mode_178;
} FollowerPlaceBesideShipMover;

typedef struct FollowerPlaceBesideShipActor {
    u8 pad_00[0x38];
    FollowerPlaceBesideShipPlacement placement;
    u8 pad_5C[0x58];
    FollowerPlaceBesideShipVec velocity_B4;
    s32 spin_C0[3];
    u8 pad_CC[0x18];
    u32 motion_E4;
    s32 arg_E8;
    u8 pad_EC[0x80];
    s16 flag_16C;
    s16 flag_16E;
    u8 pad_170[0xA];
    u16 id_17A;
    u8 pad_17C[0x10];
    f32 height_18C;
    u8 pad_190[0x38];
    FollowerPlaceBesideShipConfig *config_1C8;
    u8 pad_1CC[0xC];
    FollowerPlaceBesideShipMover *mover_1D8;
} FollowerPlaceBesideShipActor;

typedef struct FollowerPlaceBesideShipMap {
    s32 map_00;
    s32 route_04;
    s8 area_08;
} FollowerPlaceBesideShipMap;

typedef struct FollowerPlaceBesideShipSystem {
    u8 pad_00[0x88];
    u32 flags_88;
} FollowerPlaceBesideShipSystem;

typedef struct FollowerPlaceBesideShipCamera {
    u8 pad_00[0x80];
    u8 view_80[0x40];
} FollowerPlaceBesideShipCamera;

extern s32 follower_stage_class;
extern FollowerPlaceBesideShipActor *player_actor;
extern s32 player_footprint_points;
extern u32 player_change_id;
extern s32 route_fog_draw_unlit;
extern FollowerPlaceBesideShipSystem event_flag_bits;
extern FollowerPlaceBesideShipMap party_route;
extern FollowerPlaceBesideShipCamera scene_lights;

extern void words_copy_block(void *dst, const void *src, u32 size);
extern void render_matrix_set_identity(f32 (*matrix)[4]);
extern void render_matrix_rotate_zyx(f32 (*matrix)[4], s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(f32 (*matrix)[4], const FollowerPlaceBesideShipVec *source, FollowerPlaceBesideShipVec *destination);
extern void follower_sample_offset(FollowerPlaceBesideShipPlacement *offset, FollowerPlaceBesideShipActor *actor, s32 arg, f32 height);
extern s32 camera_yaw_between_points(void *view, FollowerPlaceBesideShipVec *point);
extern s32 camera_pitch_between_points(void *view, FollowerPlaceBesideShipVec *point);
extern void route_object_draw_deferred_fog(FollowerPlaceBesideShipActor *actor);

static inline s32 fn_80118AA4_moving(FollowerPlaceBesideShipMover *mover)
{
    s32 moving = 0;

    if (mover->mode_178 == 1 || mover->mode_178 == 3) {
        moving = 1;
    }
    moving = moving != 0;
    return moving;
}

void follower_place_beside_ship(FollowerPlaceBesideShipActor *actor)
{
    FollowerPlaceBesideShipActor *leader;
    FollowerPlaceBesideShipList *list;
    FollowerPlaceBesideShipPlacement offset;
    FollowerPlaceBesideShipPlacement saved;
    s32 spin_x;
    s32 spin_y;
    s32 spin_z;
    u32 motion;
    s16 flag_16C;
    s16 flag_16E;
    s32 level;
    s32 skip;
    f32 velocity_y;
    f32 velocity_z;
    f32 velocity_x;
    f32 speed;

    if (follower_stage_class == 2 || (leader = player_actor) == 0 || player_footprint_points == 1 ||
        (event_flag_bits.flags_88 & 0x2000) != 0) {
        return;
    }
    if (leader->id_17A < 0xC3B4 || leader->id_17A > 0xC47C) {
        return;
    }
    list = actor->config_1C8->list_10;
    speed = (f32)(list->count_00 > 2 ? list->value_0C : 0);
    if (0.0f == speed) {
        speed = 8.0f;
    }
    if (speed < 20.0f) {
        level = 1;
        speed /= 10.0f;
    } else {
        level = 2;
        speed /= 40.0f;
    }
    motion = actor->motion_E4;
    if ((actor->motion_E4 = *leader->config_1C8->tables_14->entries_04[level]) == 0) {
        return;
    }
    words_copy_block(&saved, &actor->placement, sizeof(FollowerPlaceBesideShipPlacement));
    velocity_x = actor->velocity_B4.x;
    velocity_y = actor->velocity_B4.y;
    velocity_z = actor->velocity_B4.z;
    spin_x = actor->spin_C0[0];
    spin_y = actor->spin_C0[1];
    spin_z = actor->spin_C0[2];
    if (actor->mover_1D8 != 0 && fn_80118AA4_moving(actor->mover_1D8)) {
        actor->placement.position.x += velocity_x;
        actor->placement.position.y += actor->velocity_B4.y;
        actor->placement.position.z += actor->velocity_B4.z;
        actor->placement.rotation[0] += actor->spin_C0[0];
        actor->placement.rotation[1] += actor->spin_C0[1];
        actor->placement.rotation[2] += actor->spin_C0[2];
    } else if (actor->flag_16C == 1) {
        f32 matrix[4][4];
        FollowerPlaceBesideShipVec moved;

        render_matrix_set_identity(matrix);
        render_matrix_rotate_zyx(matrix, actor->spin_C0[0], actor->spin_C0[1], actor->spin_C0[2]);
        render_matrix_rotate_zyx(matrix, actor->placement.rotation[0], actor->placement.rotation[1],
                    actor->placement.rotation[2]);
        render_matrix_transform_point(matrix, &actor->velocity_B4, &moved);
        actor->placement.position.x += moved.x;
        actor->placement.position.y += moved.y;
        actor->placement.position.z += moved.z;
    }
    follower_sample_offset(&offset, actor, actor->arg_E8, actor->height_18C);
    actor->placement.position.x += offset.position.x;
    actor->placement.position.y += offset.position.y;
    actor->placement.position.z += offset.position.z;
    {
        FollowerPlaceBesideShipVec origin;

        origin.x = origin.y = origin.z = 0.0f;
        actor->placement.rotation[1] = -camera_yaw_between_points(scene_lights.view_80, &origin) - 0x4000;
        origin.y = __fabs(0.005493164f * (f32)camera_pitch_between_points(scene_lights.view_80, &origin));
        if (origin.y > 90.0f) {
            origin.y = 180.0f - origin.y;
        }
    }
    actor->placement.speed_50 = speed;
    actor->placement.reach_58 = 2.0f * speed;
    actor->placement.step_54 = 2.0f;
    actor->velocity_B4.x = actor->velocity_B4.y = actor->spin_C0[0] = actor->spin_C0[1] =
        actor->spin_C0[2] = 0;
    if (level == 1) {
        actor->velocity_B4.z = -1.0f * (6.0f * speed);
    } else {
        actor->velocity_B4.z = -1.0f * (24.0f * speed);
    }
    flag_16C = actor->flag_16C;
    flag_16E = actor->flag_16E;
    actor->flag_16C = 1;
    actor->flag_16E = 0;
    if (follower_stage_class == 1) {
        route_fog_draw_unlit = 1;
    }
    {
        FollowerPlaceBesideShipVec placed;

        skip = 0;
        words_copy_block(&placed, &actor->placement, sizeof(FollowerPlaceBesideShipPlacement));
        if (party_route.map_00 == 8 && party_route.area_08 == 'a') {
            if (actor->id_17A == 0xC3B4 && player_change_id == 0xC47C) {
                actor->placement.position.y += 4.0f;
            } else if (actor->id_17A == 0xBC0 || actor->id_17A == 0xBC2) {
                actor->placement.position.y += 4.0f;
            } else if (actor->id_17A == 0xBC6) {
                actor->placement.position.y += 3.0f;
            } else {
                actor->placement.position.y += 1.0f;
            }
        } else if (party_route.map_00 == 0x22) {
            if (party_route.area_08 == 'a') {
                if (actor->id_17A == 0xBD0) {
                    actor->placement.position.y -= 1.5f;
                } else if (actor->id_17A == 0xBD4) {
                    actor->placement.position.y -= 3.1f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'b') {
                if (actor->id_17A == 0xBC2 || actor->id_17A == 0xBD6) {
                    actor->placement.position.y += 1.5f;
                } else if (actor->id_17A == 0xBC3) {
                    actor->placement.position.y += 1.5f;
                } else if (actor->id_17A == 0xBC4) {
                    actor->placement.position.y += 0.5f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'c') {
                if (actor->id_17A == 0xBD2) {
                    actor->placement.position.y -= 3000.0f;
                } else if (actor->id_17A == 0xBC7) {
                    actor->placement.position.y -= 2.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'g') {
                if (actor->id_17A == 0xBD4) {
                    actor->placement.position.y -= 3.1f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'h') {
                if (actor->id_17A == 0xBD0) {
                    actor->placement.position.y -= 1.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'i') {
                if (actor->id_17A == 0xBC7) {
                    actor->placement.position.y -= 2.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'f') {
                if (actor->id_17A == 0xBD4) {
                    actor->placement.position.y -= 3.1f;
                } else if (actor->id_17A == 0xBD2) {
                    actor->placement.position.y -= 3000.0f;
                } else if (actor->id_17A == 0xBD0) {
                    actor->placement.position.y -= 1.4f;
                } else if (actor->id_17A == 0xBC7) {
                    actor->placement.position.y -= 2.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else {
                actor->placement.position.y -= 1.5f;
            }
        } else if (party_route.map_00 == 0x23) {
            if (party_route.area_08 == 'd') {
                if (actor->id_17A == 0xBD0) {
                    actor->placement.position.y -= 1.4f;
                } else if (actor->id_17A == 0xBD4) {
                    actor->placement.position.y -= 3.1f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'g') {
                if (actor->id_17A == 0xBD0) {
                    actor->placement.position.y -= 1.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'f') {
                if (actor->id_17A == 0xBD2) {
                    actor->placement.position.y -= 3000.0f;
                } else if (actor->id_17A == 0xBC7) {
                    actor->placement.position.y -= 2.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else if (party_route.area_08 == 'i') {
                if (actor->id_17A == 0xBD2) {
                    actor->placement.position.y -= 3000.0f;
                } else if (actor->id_17A == 0xBC7) {
                    actor->placement.position.y -= 2.4f;
                } else {
                    actor->placement.position.y -= 1.5f;
                }
            } else {
                actor->placement.position.y -= 1.5f;
            }
        } else if (party_route.map_00 == 0xF7 && party_route.area_08 == 'a') {
            if (actor->id_17A == 0x7858 || actor->id_17A == 0x986E) {
                actor->placement.position.y += 3.0f;
            } else {
                actor->placement.position.y -= 0.5f;
            }
        } else if (party_route.map_00 == 0xFA && party_route.area_08 == 'a') {
            if (actor->id_17A == 0x7533) {
                actor->placement.position.y -= 1.5f;
            }
        } else if (party_route.map_00 == 0x70 && party_route.area_08 == 'b') {
            if (actor->id_17A == 0xBB8) {
                actor->placement.position.y -= 3000.0f;
            } else {
                actor->placement.position.y -= 2.7f;
            }
        } else if (party_route.map_00 == 0x70 && party_route.area_08 == 'c') {
            if (actor->id_17A == 0x7562) {
                actor->placement.position.y -= 3000.0f;
            } else {
                actor->placement.position.y -= 0.5f;
            }
        } else if (party_route.map_00 == 0x11) {
            if (actor->id_17A == 0xBC2) {
                actor->placement.position.y -= 1.7f;
            } else if (actor->id_17A == 0xBC5) {
                actor->placement.position.y += 1.5f;
            } else if (actor->id_17A == 0xBB8) {
                actor->placement.position.y -= 2.4f;
            } else if (actor->id_17A == 0xBBC) {
                actor->placement.position.y -= 3.1f;
            } else if (actor->id_17A == 0xBB9) {
                actor->placement.position.y -= 1.0f;
            } else if (actor->id_17A == 0xBC6) {
                skip = 1;
            } else {
                actor->placement.position.y -= 2.3f;
            }
        } else if (party_route.map_00 == 0xD && party_route.area_08 == 'c') {
            if (actor->id_17A == 0xBBD) {
                skip = 1;
            }
        } else {
            actor->placement.position.y -= 0.5f;
        }
        if (skip == 0) {
            route_object_draw_deferred_fog(actor);
        }
        words_copy_block(&actor->placement, &placed, sizeof(FollowerPlaceBesideShipPlacement));
    }
    actor->flag_16C = flag_16C;
    actor->flag_16E = flag_16E;
    actor->velocity_B4.x = velocity_x;
    actor->velocity_B4.y = velocity_y;
    actor->velocity_B4.z = velocity_z;
    actor->spin_C0[0] = spin_x;
    actor->spin_C0[1] = spin_y;
    actor->spin_C0[2] = spin_z;
    words_copy_block(&actor->placement, &saved, sizeof(FollowerPlaceBesideShipPlacement));
    actor->motion_E4 = motion;
}
