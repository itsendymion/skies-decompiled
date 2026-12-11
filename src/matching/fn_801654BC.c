typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct ScriptCmdMoveKeyedTrackSample {
    Vec3f position_00;
    u8 pad_0C[0x10];
    u32 route_1C;
    s32 resource_20;
    f32 speed_24;
    u32 terrain_28;
    u32 flags_2C;
} ScriptCmdMoveKeyedTrackSample;

typedef struct ScriptCmdMoveKeyedTrackTrack {
    u8 pad_00[0x14];
    s32 mode_14;
    u8 pad_18[4];
    s32 sample_count_1C;
    ScriptCmdMoveKeyedTrackSample *samples_20;
    void *resource_24;
} ScriptCmdMoveKeyedTrackTrack;

typedef struct ScriptCmdMoveKeyedTrackAnimation {
    u32 pad_00;
    u32 frame_count_04;
} ScriptCmdMoveKeyedTrackAnimation;

typedef struct ScriptCmdMoveKeyedTrackOwner {
    u8 pad_000[0x38];
    Vec3f position_038;
    Vec3i rotation_044;
    u8 pad_050[0x98];
    ScriptCmdMoveKeyedTrackAnimation *animation_E8;
    void *resource_EC;
    ScriptCmdMoveKeyedTrackAnimation *saved_animation_F0;
    void *saved_resource_F4;
    u8 pad_0F8[0x0C];
    Vec3f prior_position_104;
    Vec3i prior_rotation_110;
    u8 pad_11C[0x4C];
    s16 state_168;
    u8 pad_16A[0x22];
    f32 animation_frame_18C;
    f32 animation_step_190;
    u8 pad_194[4];
    u32 animation_changed_198;
    u32 animation_active_19C;
    f32 saved_animation_frame_1A0;
    u8 pad_1A4[0x14];
    void *height_context_1B8;
    void *owned_context_1BC;
    u8 pad_1C0[0x8C];
    Vec3f saved_position_24C;
} ScriptCmdMoveKeyedTrackOwner;

typedef struct ScriptCmdMoveKeyedTrackChild {
    u8 pad_000[8];
    ScriptCmdMoveKeyedTrackOwner *owner_008;
    u8 pad_00C[0x0E];
    s16 frame_01A;
    u16 sample_01C;
    u8 pad_01E[0x72];
    void *fallback_animation_090;
    u8 pad_094[0xE4];
    s32 mode_178;
} ScriptCmdMoveKeyedTrackChild;

typedef struct ScriptCmdMoveKeyedTrackRoot {
    u8 pad_000[0x1D8];
    ScriptCmdMoveKeyedTrackChild *child_1D8;
} ScriptCmdMoveKeyedTrackRoot;

typedef struct ScriptCmdMoveKeyedTrackGroundQuery {
    Vec3f position;
    f32 height;
    s16 valid;
    u8 pad_12[6];
} ScriptCmdMoveKeyedTrackGroundQuery;

__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f64 lbl_8034AA90;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AA9C;
__declspec(section ".sdata2") extern const f32 lbl_8034AAAC;
__declspec(section ".sdata2") extern const f32 lbl_8034AADC;

extern s32 keyed_path_sample(void *resource, s32 frame, Vec3f *position);
extern s32 actor_route_animation_if_new(s32 route, ScriptCmdMoveKeyedTrackOwner *owner, f32 speed);
extern void *route_chain_list_word(ScriptCmdMoveKeyedTrackOwner *owner, s32 resource);
extern void actor_snap_to_named_floor(ScriptCmdMoveKeyedTrackOwner *owner, u32 value);
extern s32 ground_floor_position(Vec3f *position, void *context);
extern s32 ground_heights_below(u32 mask, ScriptCmdMoveKeyedTrackGroundQuery *query, s32 count);
extern void points_to_rotation(Vec3f *first, Vec3f *second, Vec3i *angles);
extern void actor_sync_collision_list(ScriptCmdMoveKeyedTrackOwner *owner);
extern void actor_switch_animation(void *field, ScriptCmdMoveKeyedTrackOwner *owner,
                       f32 current, f32 delta);
extern void actor_copy_motion_state(ScriptCmdMoveKeyedTrackRoot *root, ScriptCmdMoveKeyedTrackOwner *owner);
extern void collision_list_update_world(void *context);

static inline s32 fn_801654BC_child_busy(ScriptCmdMoveKeyedTrackChild *child)
{
    return (child->mode_178 == 1 || child->mode_178 == 3) != 0;
}

s32 script_cmd_move_keyed_track(ScriptCmdMoveKeyedTrackRoot *root, ScriptCmdMoveKeyedTrackTrack *track)
{
    ScriptCmdMoveKeyedTrackOwner *owner;
    ScriptCmdMoveKeyedTrackChild *child;
    ScriptCmdMoveKeyedTrackGroundQuery current_query;
    ScriptCmdMoveKeyedTrackGroundQuery target_query;
    Vec3i movement_angles;
    Vec3i target_angles;
    Vec3f target_position;
    f32 previous_height;
    s32 sample_index;
    s32 active;

    owner = root->child_1D8->owner_008;
    child = root->child_1D8;
    active = child == 0 ? 0 : fn_801654BC_child_busy(child);
    if (active != 0) {
        return 0;
    }

    switch (owner->state_168) {
    case 0: {
        f32 speed;

        child->sample_01C = 0;
        child->frame_01A = 0;
        speed = track->samples_20[0].speed_24;
        if (lbl_8034AA98 == speed) {
            speed = lbl_8034AA88;
        }
        if (0.0f != speed) {
            speed = lbl_8034AA88 / speed;
        }

        if (track->samples_20[0].route_1C == 0xFFFFFFFFU) {
            owner->saved_animation_F0 = owner->animation_E8;
            owner->saved_animation_frame_1A0 = owner->animation_frame_18C;
            owner->animation_E8 = 0;
            owner->animation_frame_18C = 0.0f;
            owner->animation_step_190 = 0.0f;
            owner->animation_active_19C = 1;
            owner->animation_changed_198 = 1;
        } else if (track->samples_20[0].route_1C == 0x7FFFFFFFU) {
            actor_route_animation_if_new(0xFF, owner, speed);
        } else {
            actor_route_animation_if_new(track->samples_20[0].route_1C, owner, speed);
        }

        if (track->samples_20[0].resource_20 == 0x7FFFFFFF) {
            owner->saved_resource_F4 = owner->resource_EC;
            owner->resource_EC = 0;
        } else {
            void *resource =
                route_chain_list_word(owner, track->samples_20[0].resource_20);
            if (resource != owner->resource_EC) {
                owner->saved_resource_F4 = owner->resource_EC;
                owner->resource_EC = resource;
            }
        }

        if (track->samples_20[0].terrain_28 != 0x7FFFFFFF &&
            track->samples_20[0].terrain_28 != 0xFFFFFFFFU) {
            actor_snap_to_named_floor(owner, track->samples_20[0].terrain_28);
        }

        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        if (owner->owned_context_1BC != 0) {
            collision_list_update_world(owner->owned_context_1BC);
        }
        owner->state_168 = 1;
        /* fall through */
    }
    case 1:
        owner->state_168 = 2;
        /* fall through */
    case 2:
        previous_height = owner->position_038.y;
        owner->prior_position_104.x = owner->position_038.x;
        owner->prior_position_104.y = owner->position_038.y;
        owner->prior_position_104.z = owner->position_038.z;
        owner->prior_rotation_110.x = owner->rotation_044.x;
        owner->prior_rotation_110.y = owner->rotation_044.y;
        owner->prior_rotation_110.z = owner->rotation_044.z;

        sample_index = keyed_path_sample(track->resource_24, child->frame_01A,
                                   &owner->position_038);
        if (sample_index == -1) {
            owner->position_038.x =
                track->samples_20[track->sample_count_1C - 1].position_00.x;
            if (track->samples_20[track->sample_count_1C - 1].position_00.y !=
                lbl_8034AA9C) {
                owner->position_038.y =
                    track->samples_20[track->sample_count_1C - 1].position_00.y;
            }
            owner->position_038.z =
                track->samples_20[track->sample_count_1C - 1].position_00.z;
            actor_sync_collision_list(owner);

            if (track->samples_20[track->sample_count_1C - 1].terrain_28 !=
                    0x7FFFFFFF &&
                track->samples_20[track->sample_count_1C - 1].terrain_28 !=
                    0xFFFFFFFFU) {
                actor_snap_to_named_floor(
                    owner,
                    track->samples_20[track->sample_count_1C - 1].terrain_28);
            }

            if (track->mode_14 == 0) {
                if (child->fallback_animation_090 == 0) {
                    owner->animation_step_190 = 0.0f;
                } else {
                    actor_switch_animation(child->fallback_animation_090, owner,
                                owner->animation_step_190, lbl_8034AADC);
                }
            }

            actor_copy_motion_state(root, owner);
            return 0;
        }

        if (sample_index != child->sample_01C) {
            f32 speed = track->samples_20[sample_index].speed_24;

            if (lbl_8034AA98 == speed) {
                speed = lbl_8034AA88;
            }
            if (0.0f != speed) {
                speed = lbl_8034AA88 / speed;
            }

            if (track->samples_20[sample_index].route_1C == 0xFFFFFFFFU) {
                owner->saved_animation_F0 = owner->animation_E8;
                owner->saved_animation_frame_1A0 = owner->animation_frame_18C;
                owner->animation_E8 = 0;
                owner->animation_frame_18C = 0.0f;
                owner->animation_step_190 = 0.0f;
                owner->animation_active_19C = 1;
                owner->animation_changed_198 = 1;
            } else if (track->samples_20[sample_index].route_1C ==
                       0x7FFFFFFFU) {
                actor_route_animation_if_new(0xFF, owner, speed);
            } else {
                actor_route_animation_if_new(track->samples_20[sample_index].route_1C, owner,
                            speed);
            }

            if (track->samples_20[sample_index].resource_20 == 0x7FFFFFFF) {
                owner->saved_resource_F4 = owner->resource_EC;
                owner->resource_EC = 0;
            } else {
                void *resource = route_chain_list_word(
                    owner, track->samples_20[sample_index].resource_20);
                if (resource != owner->resource_EC) {
                    owner->saved_resource_F4 = owner->resource_EC;
                    owner->resource_EC = resource;
                }
            }

            if (track->samples_20[sample_index].terrain_28 != 0x7FFFFFFF &&
                track->samples_20[sample_index].terrain_28 != 0xFFFFFFFFU) {
                actor_snap_to_named_floor(owner,
                            track->samples_20[sample_index].terrain_28);
            }
            child->sample_01C = sample_index;
        }

        if ((u32)sample_index < ((u32)track->sample_count_1C - 1U)) {
            if ((track->samples_20 + sample_index)[1].terrain_28 !=
                    0x7FFFFFFF &&
                (track->samples_20 + sample_index)[1].terrain_28 !=
                    0xFFFFFFFFU &&
                track->samples_20[sample_index].position_00.y ==
                    lbl_8034AA9C) {
                actor_snap_to_named_floor(owner,
                            track->samples_20[sample_index].terrain_28);
            }
        }

        {
            if (track->samples_20[sample_index].position_00.y ==
                    lbl_8034AA9C &&
                track->samples_20[sample_index].terrain_28 != 0xFFFFFFFFU) {
                if (owner->height_context_1B8 != 0) {
                    if (ground_floor_position(&owner->position_038,
                                    owner->height_context_1B8) == 0) {
                        owner->position_038.y = previous_height;
                    }
                } else {
                    current_query.position.x = owner->position_038.x;
                    current_query.position.y = owner->position_038.y;
                    current_query.position.z = owner->position_038.z;
                    if (ground_heights_below(0xFFFF, &current_query, 1) != 0) {
                        if (current_query.valid != 0) {
                            owner->position_038.y = current_query.height;
                        } else {
                            owner->position_038.y = previous_height;
                        }
                    }
                }
            }

            if (child->frame_01A != 0) {
                points_to_rotation(&owner->saved_position_24C,
                            &owner->position_038, &movement_angles);
                owner->rotation_044.y = movement_angles.y;
            } else {
                target_position.x =
                    track->samples_20[sample_index].position_00.x;
                target_position.y =
                    track->samples_20[sample_index].position_00.y;
                target_position.z =
                    track->samples_20[sample_index].position_00.z;
                if (lbl_8034AA9C == target_position.y &&
                    track->samples_20[sample_index].terrain_28 !=
                        0xFFFFFFFFU) {
                    if (owner->height_context_1B8 != 0) {
                        if (ground_floor_position(&owner->position_038,
                                        owner->height_context_1B8) == 0) {
                            target_position.y = previous_height;
                        }
                    } else {
                        target_query.position.x = owner->position_038.x;
                        target_query.position.y = owner->position_038.y;
                        target_query.position.z = owner->position_038.z;
                        if (ground_heights_below(0xFFFF, &target_query, 1) != 0) {
                            if (target_query.valid != 0) {
                                target_position.y = target_query.height;
                            } else {
                                target_position.y = previous_height;
                            }
                        }
                    }
                }
                points_to_rotation(&owner->position_038, &target_position,
                            &target_angles);
                owner->rotation_044.y = target_angles.y;
            }

            actor_sync_collision_list(owner);
            child->frame_01A++;
            owner->saved_position_24C.x = owner->position_038.x;
            owner->saved_position_24C.y = owner->position_038.y;
            owner->saved_position_24C.z = owner->position_038.z;

            if (track->samples_20[sample_index].route_1C == 0x7FFFFFFFU) {
                owner->animation_frame_18C = 0.0f;
            } else if (track->samples_20[sample_index].route_1C ==
                       0x7FFFFFFEU) {
                owner->animation_frame_18C =
                    (f32)owner->animation_E8->frame_count_04 - lbl_8034AA88;
            }

            if (track->samples_20[sample_index].flags_2C == 0) {
                if (0.0f < owner->animation_step_190) {
                    if (owner->animation_frame_18C >=
                        (f32)owner->animation_E8->frame_count_04 - lbl_8034AAAC) {
                        if (child->fallback_animation_090 == 0) {
                            owner->animation_step_190 = 0.0f;
                        } else {
                            owner->animation_E8 = child->fallback_animation_090;
                        }
                    } else if (owner->animation_frame_18C +
                                   owner->animation_step_190 >
                               (f32)owner->animation_E8->frame_count_04 -
                                   lbl_8034AA88) {
                        track->samples_20[sample_index].route_1C =
                            0x7FFFFFFEU;
                    }
                } else {
                    if (owner->animation_frame_18C <
                        (f32)__fabs(owner->animation_step_190)) {
                        if (owner->animation_frame_18C != 0.0f) {
                            track->samples_20[sample_index].route_1C =
                                0x7FFFFFFFU;
                        } else if (child->fallback_animation_090 == 0) {
                            owner->animation_step_190 = 0.0f;
                        } else {
                            owner->animation_E8 = child->fallback_animation_090;
                        }
                    } else if (owner->animation_frame_18C +
                                   owner->animation_step_190 <
                               0.0f) {
                        track->samples_20[sample_index].route_1C =
                            0x7FFFFFFFU;
                    }
                }
            }
        }
        break;

    default:
        break;
    }

    actor_copy_motion_state(root, owner);
    return 1;
}
