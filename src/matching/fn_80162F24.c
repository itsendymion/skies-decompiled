typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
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

typedef struct ScriptCmdMovePathAnimatingSample {
    Vec3f position_00;
    Vec3f rotation_0C;
    f32 mode_18;
    u32 selector_1C;
    u32 resource_20;
    f32 divisor_24;
    u32 event_28;
    u32 hold_2C;
} ScriptCmdMovePathAnimatingSample;

typedef struct ScriptCmdMovePathAnimatingPath {
    u8 pad_00[0xC];
    Vec3f **points_0C;
} ScriptCmdMovePathAnimatingPath;

typedef struct ScriptCmdMovePathAnimatingTrack {
    u8 pad_00[0x1C];
    s32 sample_count_1C;
    ScriptCmdMovePathAnimatingSample *samples_20;
    ScriptCmdMovePathAnimatingPath *path_24;
} ScriptCmdMovePathAnimatingTrack;

typedef struct ScriptCmdMovePathAnimatingAnimation {
    u8 pad_00[4];
    u32 frame_count_04;
} ScriptCmdMovePathAnimatingAnimation;

typedef struct ScriptCmdMovePathAnimatingOwner {
    u8 pad_000[0x38];
    Vec3f position_038;
    s32 rotation_044[3];
    u8 pad_050[0x98];
    ScriptCmdMovePathAnimatingAnimation *animation_0E8;
    void *resource_0EC;
    ScriptCmdMovePathAnimatingAnimation *previous_animation_0F0;
    void *previous_resource_0F4;
    u8 pad_0F8[0xC];
    Vec3f prior_position_104;
    s32 prior_rotation_110[3];
    u8 pad_11C[0x4C];
    s16 state_168;
    u8 pad_16A[0x22];
    f32 frame_18C;
    f32 speed_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 stopped_19C;
    f32 previous_frame_1A0;
    u8 pad_1A4[0x14];
    void *height_context_1B8;
    void *effect_1BC;
    u8 pad_1C0[0x8C];
    Vec3f saved_position_24C;
} ScriptCmdMovePathAnimatingOwner;

typedef struct ScriptCmdMovePathAnimatingChild {
    u8 pad_000[8];
    ScriptCmdMovePathAnimatingOwner *owner_008;
    u8 pad_00C[0x0E];
    s16 frame_01A;
    u16 sample_01C;
    u8 pad_01E[0x72];
    ScriptCmdMovePathAnimatingAnimation *loop_090;
    u8 pad_094[0xE4];
    s32 mode_178;
} ScriptCmdMovePathAnimatingChild;

typedef struct ScriptCmdMovePathAnimatingRoot {
    u8 pad_000[0x1D8];
    ScriptCmdMovePathAnimatingChild *child_1D8;
} ScriptCmdMovePathAnimatingRoot;

typedef struct ScriptCmdMovePathAnimatingHeightQuery {
    Vec3f position;
    f32 height;
    s16 valid;
    u8 pad_12[6];
} ScriptCmdMovePathAnimatingHeightQuery;

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA88;
extern const f32 lbl_8034AA98;
extern const f32 lbl_8034AA9C;
extern const f32 lbl_8034AAAC;
extern const f32 lbl_8034AADC;

extern double __fabs(double value);
extern s32 keyed_path_sample(ScriptCmdMovePathAnimatingPath *path, s16 frame, Vec3f *position);
extern void actor_route_animation_if_new(u32 selector, ScriptCmdMovePathAnimatingOwner *owner, f32 rate);
extern void *route_chain_list_word(ScriptCmdMovePathAnimatingOwner *owner, u32 resource);
extern void actor_snap_to_named_floor(ScriptCmdMovePathAnimatingOwner *owner, u32 event);
extern void points_to_rotation(Vec3f *from, Vec3f *to, Vec3i *rotation);
extern void actor_sync_collision_list(ScriptCmdMovePathAnimatingOwner *owner);
extern void actor_switch_animation(ScriptCmdMovePathAnimatingAnimation *animation, ScriptCmdMovePathAnimatingOwner *owner, f32 speed, f32 delta);
extern void actor_copy_motion_state(ScriptCmdMovePathAnimatingRoot *root, ScriptCmdMovePathAnimatingOwner *owner);
extern void collision_list_update_world(void *effect);
extern s32 ground_floor_position(Vec3f *position, void *context);
extern s32 ground_heights_below(u32 mask, ScriptCmdMovePathAnimatingHeightQuery *query, s32 count);

static inline s32 fn_80162F24_child_busy(ScriptCmdMovePathAnimatingChild *child)
{
    return (child->mode_178 == 1 || child->mode_178 == 3) != 0;
}

s32 script_cmd_move_path_animating(ScriptCmdMovePathAnimatingRoot *root, ScriptCmdMovePathAnimatingTrack *track)
{
    ScriptCmdMovePathAnimatingOwner *owner;
    s32 index;
    ScriptCmdMovePathAnimatingChild *child;
    s32 offset;
    f32 divisor;
    f32 raw_divisor;
    u32 selector;
    u32 event;
    ScriptCmdMovePathAnimatingHeightQuery query;
    ScriptCmdMovePathAnimatingHeightQuery target_query;
    Vec3i rotation;
    Vec3i facing;
    Vec3f target;
    f32 previous_height;
    s32 active;

    owner = root->child_1D8->owner_008;
    child = root->child_1D8;
    active = child == 0 ? 0 : fn_80162F24_child_busy(child);
    if (active != 0) {
        return 0;
    }

    switch (owner->state_168) {
    case 0:
        child->sample_01C = 0;
        child->frame_01A = 0;
        offset = (s32)track->samples_20[0].mode_18;
        raw_divisor = track->samples_20[0].divisor_24;
        if (lbl_8034AA98 == raw_divisor) {
            raw_divisor = lbl_8034AA88;
        }
        divisor = raw_divisor;
        if (lbl_8034AA80 != raw_divisor) {
            divisor = lbl_8034AA88 / raw_divisor;
        }
        selector = track->samples_20[0].selector_1C;
        if (selector == 0xFFFFFFFF) {
            owner->previous_animation_0F0 = owner->animation_0E8;
            owner->previous_frame_1A0 = owner->frame_18C;
            owner->animation_0E8 = 0;
            owner->frame_18C = lbl_8034AA80;
            owner->speed_190 = lbl_8034AA80;
            owner->stopped_19C = 1;
            owner->changed_198 = 1;
        } else if (selector == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, owner, divisor);
        } else {
            actor_route_animation_if_new(selector, owner, divisor);
        }
        if (track->samples_20[0].resource_20 == 0x7FFFFFFF) {
            owner->previous_resource_0F4 = owner->resource_0EC;
            owner->resource_0EC = 0;
        } else {
            void *resource = route_chain_list_word(owner, track->samples_20[0].resource_20);
            if (resource != owner->resource_0EC) {
                owner->previous_resource_0F4 = owner->resource_0EC;
                owner->resource_0EC = resource;
            }
        }
        if (offset == 0 || offset == 1) {
            owner->position_038.x = track->samples_20[0].position_00.x;
            owner->position_038.z = track->samples_20[0].position_00.z;
        }
        event = track->samples_20[0].event_28;
        if (event != 0x7FFFFFFF && event != 0xFFFFFFFF) {
            actor_snap_to_named_floor(owner, event);
        }
        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        if (owner->effect_1BC != 0) {
            collision_list_update_world(owner->effect_1BC);
        }
        owner->state_168 = 1;
    case 1:
        previous_height = owner->position_038.y;
        owner->prior_position_104.x = owner->position_038.x;
        owner->prior_position_104.y = owner->position_038.y;
        owner->prior_position_104.z = owner->position_038.z;
        owner->prior_rotation_110[0] = owner->rotation_044[0];
        owner->prior_rotation_110[1] = owner->rotation_044[1];
        owner->prior_rotation_110[2] = owner->rotation_044[2];
        index = keyed_path_sample(track->path_24, child->frame_01A, &owner->position_038);
        if (index == -1) {
            owner->position_038.x = track->samples_20[track->sample_count_1C - 1].position_00.x;
            if (lbl_8034AA9C != track->samples_20[track->sample_count_1C - 1].position_00.y) {
                owner->position_038.y = track->samples_20[track->sample_count_1C - 1].position_00.y;
            }
            owner->position_038.z = track->samples_20[track->sample_count_1C - 1].position_00.z;
            points_to_rotation(&owner->saved_position_24C, &owner->position_038, (Vec3i *)owner->rotation_044);
            actor_sync_collision_list(owner);
            event = track->samples_20[track->sample_count_1C - 1].event_28;
            if (event != 0x7FFFFFFF && event != 0xFFFFFFFF) {
                actor_snap_to_named_floor(owner, event);
            }
            if (child->loop_090 == 0) {
                owner->speed_190 = lbl_8034AA80;
            } else {
                actor_switch_animation(child->loop_090, owner, owner->speed_190, lbl_8034AADC);
            }
            actor_copy_motion_state(root, owner);
            return 0;
        }
        if (index != child->sample_01C) {
            if (lbl_8034AA98 == track->samples_20[index].divisor_24) {
                divisor = lbl_8034AA88;
            } else {
                divisor = track->samples_20[index].divisor_24;
            }
            if (lbl_8034AA80 != divisor) {
                divisor = lbl_8034AA88 / divisor;
            }
            selector = track->samples_20[index].selector_1C;
            if (selector == 0xFFFFFFFF) {
                owner->previous_animation_0F0 = owner->animation_0E8;
                owner->previous_frame_1A0 = owner->frame_18C;
                owner->animation_0E8 = 0;
                owner->frame_18C = lbl_8034AA80;
                owner->speed_190 = lbl_8034AA80;
                owner->stopped_19C = 1;
                owner->changed_198 = 1;
            } else if (selector == 0x7FFFFFFF) {
                actor_route_animation_if_new(0xFF, owner, divisor);
            } else {
                actor_route_animation_if_new(selector, owner, divisor);
            }
            if (track->samples_20[index].resource_20 == 0x7FFFFFFF) {
                owner->previous_resource_0F4 = owner->resource_0EC;
                owner->resource_0EC = 0;
            } else {
                void *resource = route_chain_list_word(owner, track->samples_20[index].resource_20);
                if (resource != owner->resource_0EC) {
                    owner->previous_resource_0F4 = owner->resource_0EC;
                    owner->resource_0EC = resource;
                }
            }
            event = track->samples_20[index].event_28;
            if (event != 0x7FFFFFFF && event != 0xFFFFFFFF) {
                actor_snap_to_named_floor(owner, event);
            }
            child->sample_01C = index;
        }
        if (lbl_8034AA9C == track->samples_20[index].position_00.y && track->samples_20[index].event_28 != 0xFFFFFFFF) {
            if (owner->height_context_1B8 != 0) {
                if (ground_floor_position(&owner->position_038, owner->height_context_1B8) == 0) {
                    owner->position_038.y = previous_height;
                }
            } else {
                query.position.x = owner->position_038.x;
                query.position.y = owner->position_038.y;
                query.position.z = owner->position_038.z;
                if (ground_heights_below(0xFFFF, &query, 1) != 0) {
                    if (query.valid != 0) {
                        owner->position_038.y = query.height;
                    } else {
                        owner->position_038.y = previous_height;
                    }
                }
            }
        }
        if (child->frame_01A != 0) {
            points_to_rotation(&owner->saved_position_24C, &owner->position_038, &rotation);
            owner->rotation_044[0] = rotation.x;
            owner->rotation_044[1] = rotation.y;
            owner->rotation_044[2] = rotation.z;
        } else {
            target.x = track->path_24->points_0C[index + 1]->x;
            target.y = track->path_24->points_0C[index + 1]->y;
            target.z = track->path_24->points_0C[index + 1]->z;
            if (lbl_8034AA9C == track->path_24->points_0C[index]->y) {
                if (owner->height_context_1B8 != 0) {
                    if (ground_floor_position(&owner->position_038, owner->height_context_1B8) == 0) {
                        target.y = previous_height;
                    }
                } else {
                    target_query.position.x = owner->position_038.x;
                    target_query.position.y = owner->position_038.y;
                    target_query.position.z = owner->position_038.z;
                    if (ground_heights_below(0xFFFF, &target_query, 1) != 0) {
                        if (target_query.valid != 0) {
                            target.y = target_query.height;
                        } else {
                            target.y = previous_height;
                        }
                    }
                }
            }
            points_to_rotation(&owner->position_038, &target, &facing);
            owner->rotation_044[1] = facing.y;
        }
        actor_sync_collision_list(owner);
        child->frame_01A++;
        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        if (track->samples_20[index].hold_2C == 0) {
            if (lbl_8034AA80 < owner->speed_190) {
                if (owner->frame_18C >= (f32)owner->animation_0E8->frame_count_04 - lbl_8034AAAC) {
                    if (child->loop_090 == 0) {
                        owner->speed_190 = lbl_8034AA80;
                    } else {
                        owner->animation_0E8 = child->loop_090;
                    }
                } else if (owner->frame_18C + owner->speed_190 >
                           (f32)owner->animation_0E8->frame_count_04 - lbl_8034AA88) {
                    track->samples_20[index].selector_1C = 0x7FFFFFFE;
                }
            } else if (owner->frame_18C < (f32)__fabs(owner->speed_190)) {
                if (lbl_8034AA80 != owner->frame_18C) {
                    track->samples_20[index].selector_1C = 0x7FFFFFFF;
                } else if (child->loop_090 == 0) {
                    owner->speed_190 = lbl_8034AA80;
                } else {
                    owner->animation_0E8 = child->loop_090;
                }
            } else if (owner->frame_18C + owner->speed_190 < lbl_8034AA80) {
                track->samples_20[index].selector_1C = 0x7FFFFFFF;
            }
        }
        break;
    }
    actor_copy_motion_state(root, owner);
    return 1;
}
