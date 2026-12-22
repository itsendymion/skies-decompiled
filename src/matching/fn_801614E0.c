typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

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

typedef struct ScriptCmdMoveKeyedPathSample {
    Vec3f position_00;
    Vec3f rotation_0C;
    f32 duration_18;
    u8 pad_1C[0x14];
} ScriptCmdMoveKeyedPathSample;

typedef struct ScriptCmdMoveKeyedPathTrack {
    u8 pad_00[0x1C];
    s32 sample_count_1C;
    ScriptCmdMoveKeyedPathSample *samples_20;
    void *resource_24;
} ScriptCmdMoveKeyedPathTrack;

typedef struct ScriptCmdMoveKeyedPathOwner {
    u8 pad_000[0x38];
    Vec3f position_038;
    s32 rotation_044[3];
    u8 pad_050[0xB4];
    Vec3f prior_position_104;
    s32 prior_rotation_110[3];
    u8 pad_11C[0x4C];
    s16 state_168;
    u8 pad_16A[0x4E];
    void *height_context_1B8;
    u8 pad_1BC[0x50];
    s32 saved_rotation_20C[3];
    u8 pad_218[0x34];
    Vec3f saved_position_24C;
} ScriptCmdMoveKeyedPathOwner;

typedef struct ScriptCmdMoveKeyedPathChild {
    u8 pad_000[8];
    ScriptCmdMoveKeyedPathOwner *owner_008;
    u8 pad_00C[0x0E];
    s16 frame_01A;
    u16 sample_01C;
    u8 pad_01E[0x15A];
    s32 mode_178;
} ScriptCmdMoveKeyedPathChild;

typedef struct ScriptCmdMoveKeyedPathRoot {
    u8 pad_000[0x1D8];
    ScriptCmdMoveKeyedPathChild *child_1D8;
} ScriptCmdMoveKeyedPathRoot;

typedef struct ScriptCmdMoveKeyedPathHeightQuery {
    Vec3f position;
    f32 height;
    s16 valid;
    u8 pad_12[6];
} ScriptCmdMoveKeyedPathHeightQuery;

extern const f32 lbl_8034AA98;
extern const f32 lbl_8034AA9C;
extern const f32 lbl_8034AAA8;
__declspec(section ".rodata") const Vec3i keyed_path_rotation_step = {0, 0, 0};

extern s32 keyed_path_sample(void *resource, s16 frame, Vec3f *position);
extern s32 ground_snap_point_surface_id(Vec3f *position);
extern s32 ground_floor_named_mesh(Vec3f *position, void *context, u32 mask, u16 id);
extern s32 ground_heights_below(u32 mask, Vec3f *position, s32 count);
extern void actor_sync_collision_list(ScriptCmdMoveKeyedPathOwner *owner);
extern void actor_copy_motion_state(ScriptCmdMoveKeyedPathRoot *root, ScriptCmdMoveKeyedPathOwner *owner);

s32 script_cmd_move_keyed_path(ScriptCmdMoveKeyedPathRoot *root, ScriptCmdMoveKeyedPathTrack *track)
{
    ScriptCmdMoveKeyedPathOwner *owner = root->child_1D8->owner_008;
    ScriptCmdMoveKeyedPathChild *child = root->child_1D8;
    ScriptCmdMoveKeyedPathHeightQuery fallback_query;
    ScriptCmdMoveKeyedPathHeightQuery sample_query;
    Vec3i rotation_step;
    f32 previous_height;
    s32 sample_index;
    s32 duration;
    s32 status;
    s32 active;

    if (child == 0) {
        active = 0;
    } else {
        status = child->mode_178;
        active = status == 1 || status == 3;
        active = (u32)(-active | active) >> 31;
    }
    if (active != 0) {
        return 0;
    }

    switch (owner->state_168) {
    case 0:
        child->sample_01C = 0;
        child->frame_01A = 0;
        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        owner->saved_rotation_20C[0] = owner->rotation_044[0];
        owner->saved_rotation_20C[1] = owner->rotation_044[1];
        owner->saved_rotation_20C[2] = owner->rotation_044[2];
        owner->saved_rotation_20C[0] &= 0xFFFF;
        owner->saved_rotation_20C[1] &= 0xFFFF;
        owner->saved_rotation_20C[2] &= 0xFFFF;
        actor_sync_collision_list(owner);
        owner->state_168 = 1;
        /* fall through */

    case 1:
        previous_height = owner->position_038.y;
        owner->prior_position_104.x = owner->position_038.x;
        owner->prior_position_104.y = owner->position_038.y;
        owner->prior_position_104.z = owner->position_038.z;
        owner->prior_rotation_110[0] = owner->rotation_044[0];
        owner->prior_rotation_110[1] = owner->rotation_044[1];
        owner->prior_rotation_110[2] = owner->rotation_044[2];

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
            if (track->samples_20[track->sample_count_1C - 1].rotation_0C.x !=
                lbl_8034AA98) {
                owner->rotation_044[0] = (s32)(
                    lbl_8034AAA8 *
                    track->samples_20[track->sample_count_1C - 1].rotation_0C.x);
            }
            if (track->samples_20[track->sample_count_1C - 1].rotation_0C.y !=
                lbl_8034AA98) {
                owner->rotation_044[1] = (s32)(
                    lbl_8034AAA8 *
                    track->samples_20[track->sample_count_1C - 1].rotation_0C.y);
            }
            if (track->samples_20[track->sample_count_1C - 1].rotation_0C.z !=
                lbl_8034AA98) {
                owner->rotation_044[2] = (s32)(
                    lbl_8034AAA8 *
                    track->samples_20[track->sample_count_1C - 1].rotation_0C.z);
            }

            if (track->samples_20[track->sample_count_1C - 1].position_00.y ==
                lbl_8034AA9C) {
                s32 id = ground_snap_point_surface_id(&owner->position_038);
                if (owner->height_context_1B8 != 0) {
                    if (ground_floor_named_mesh(&owner->position_038,
                                    owner->height_context_1B8, 0xFFFF,
                                    (u16)id) == 0) {
                        owner->position_038.y = previous_height;
                    }
                } else {
                    fallback_query.position.x = owner->position_038.x;
                    fallback_query.position.y = owner->position_038.y;
                    fallback_query.position.z = owner->position_038.z;
                    if (ground_heights_below(0xFFFF, &fallback_query.position, 1) != 0) {
                        if (fallback_query.valid != 0) {
                            owner->position_038.y = fallback_query.height;
                        } else {
                            owner->position_038.y = previous_height;
                        }
                    }
                }
            }
            actor_sync_collision_list(owner);
            actor_copy_motion_state(root, owner);
            return 0;
        }

        if (sample_index != child->sample_01C) {
            child->sample_01C = sample_index;
        }
        if (track->samples_20[sample_index].position_00.y == lbl_8034AA9C) {
            s32 id = ground_snap_point_surface_id(&owner->position_038);
            if (owner->height_context_1B8 != 0) {
                if (ground_floor_named_mesh(&owner->position_038,
                                owner->height_context_1B8, 0xFFFF,
                                (u16)id) == 0) {
                    owner->position_038.y = previous_height;
                }
            } else {
                sample_query.position.x = owner->position_038.x;
                sample_query.position.y = owner->position_038.y;
                sample_query.position.z = owner->position_038.z;
                if (ground_heights_below(0xFFFF, &sample_query.position, 1) != 0) {
                    if (sample_query.valid != 0) {
                        owner->position_038.y = sample_query.height;
                    } else {
                        owner->position_038.y = previous_height;
                    }
                }
            }
        }

        rotation_step = keyed_path_rotation_step;
        duration = (s32)track->samples_20[sample_index].duration_18;
        if (duration == 0) {
            duration = 1;
        }

        if (sample_index == 0) {
            if (3.402823466e+38F !=
                track->samples_20[sample_index].rotation_0C.x) {
                s32 difference =
                    (s32)(lbl_8034AAA8 *
                          track->samples_20[sample_index].rotation_0C.x) -
                    owner->saved_rotation_20C[0];
                if (difference > 0x8000) {
                    difference -= 0x10000;
                } else if (-difference > 0x8000) {
                    difference += 0x10000;
                }
                rotation_step.x = difference / duration;
            }
            if (3.402823466e+38F !=
                track->samples_20[sample_index].rotation_0C.y) {
                s32 difference =
                    (s32)(lbl_8034AAA8 *
                          track->samples_20[sample_index].rotation_0C.y) -
                    owner->saved_rotation_20C[1];
                if (difference > 0x8000) {
                    difference -= 0x10000;
                } else if (-difference > 0x8000) {
                    difference += 0x10000;
                }
                rotation_step.y = difference / duration;
            }
            if (3.402823466e+38F !=
                track->samples_20[sample_index].rotation_0C.z) {
                s32 difference =
                    (s32)(lbl_8034AAA8 *
                          track->samples_20[sample_index].rotation_0C.z) -
                    owner->saved_rotation_20C[2];
                if (difference > 0x8000) {
                    difference -= 0x10000;
                } else if (-difference > 0x8000) {
                    difference += 0x10000;
                }
                rotation_step.z = difference / duration;
            }
            owner->rotation_044[0] += rotation_step.x;
            owner->rotation_044[1] += rotation_step.y;
            owner->rotation_044[2] += rotation_step.z;
        } else {
            {
                f32 target_rotation =
                    track->samples_20[sample_index].rotation_0C.x;
                if (3.402823466e+38F != target_rotation) {
                    s32 difference =
                        (s32)(lbl_8034AAA8 * target_rotation) -
                        (s32)(lbl_8034AAA8 *
                              track->samples_20[sample_index - 1].rotation_0C.x);
                    if (difference > 0x8000) {
                        difference -= 0x10000;
                    } else if (-difference > 0x8000) {
                        difference += 0x10000;
                    }
                    rotation_step.x = difference / duration;
                }
            }
            {
                f32 target_rotation =
                    track->samples_20[sample_index].rotation_0C.y;
                if (3.402823466e+38F != target_rotation) {
                    s32 difference =
                        (s32)(lbl_8034AAA8 * target_rotation) -
                        (s32)(lbl_8034AAA8 *
                              track->samples_20[sample_index - 1].rotation_0C.y);
                    if (difference > 0x8000) {
                        difference -= 0x10000;
                    } else if (-difference > 0x8000) {
                        difference += 0x10000;
                    }
                    rotation_step.y = difference / duration;
                }
            }
            {
                f32 target_rotation =
                    track->samples_20[sample_index].rotation_0C.z;
                if (3.402823466e+38F != target_rotation) {
                    s32 difference =
                        (s32)(lbl_8034AAA8 * target_rotation) -
                        (s32)(lbl_8034AAA8 *
                              track->samples_20[sample_index - 1].rotation_0C.z);
                    if (difference > 0x8000) {
                        difference -= 0x10000;
                    } else if (-difference > 0x8000) {
                        difference += 0x10000;
                    }
                    rotation_step.z = difference / duration;
                }
            }
            owner->rotation_044[0] += rotation_step.x;
            owner->rotation_044[1] += rotation_step.y;
            owner->rotation_044[2] += rotation_step.z;
        }
        actor_sync_collision_list(owner);
        child->frame_01A++;
        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        break;

    default:
        break;
    }

    actor_copy_motion_state(root, owner);
    return 1;
}
