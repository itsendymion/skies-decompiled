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

typedef struct Route {
    u32 unknown_00;
    u32 count_04;
} Route;

typedef struct Destination {
    Vec3f position_00;
    u8 pad_0C[0x0C];
    f32 field_18;
    s32 route_1C;
    s32 secondary_20;
    f32 duration_24;
    s32 collision_28;
    void *gate_2C;
} Destination;

typedef struct Config {
    Vec3f position_00;
    u8 pad_0C[0x10];
    s32 route_1C;
    s32 secondary_20;
    f32 duration_24;
    s32 collision_28;
    void *gate_2C;
    u8 pad_30[4];
    f32 height_34;
    u8 pad_38[0x10];
    f32 field_48;
    s32 next_route_4C;
    s32 next_secondary_50;
    f32 next_duration_54;
    u32 frame_count_58;
    void *field_5C;
    Vec3f destination_60;
    u8 pad_6C[0x10];
    s32 final_route_7C;
    s32 final_secondary_80;
    f32 final_duration_84;
    s32 destination_collision_88;
} Config;

typedef struct Owner {
    u8 pad_000[0x38];
    Vec3f position_038;
    s32 rotation_044[3];
    u8 pad_050[0x98];
    Route *current_E8;
    Route *current_EC;
    Route *previous_F0;
    Route *previous_F4;
    u8 pad_0F8[0x0C];
    Vec3f prior_position_104;
    s32 prior_rotation_110[3];
    u8 pad_11C[0x4C];
    s16 state_168;
    u8 pad_16A[6];
    u16 index_170;
    u8 pad_172[0x1A];
    f32 phase_18C;
    f32 speed_190;
    u8 pad_194[4];
    s32 changed_198;
    s32 active_19C;
    f32 previous_phase_1A0;
    u8 pad_1A4[0x14];
    void *height_context_1B8;
    void *field_1BC;
    u8 pad_1C0[0x8C];
    Vec3f saved_position_24C;
} Owner;

typedef struct Child {
    u8 pad_000[8];
    Owner *owner_008;
    u8 pad_00C[0x0E];
    s16 frame_01A;
    u16 sample_01C;
    u8 pad_01E[0x15A];
    s32 mode_178;
    u8 pad_17C[0x14];
    void *fallback_190;
} Child;

typedef struct Root {
    u8 pad_000[0x1D8];
    Child *child_1D8;
} Root;

typedef struct Event {
    u8 pad_00[0x20];
    f32 elapsed_20;
    f32 duration_24;
    f32 step_28;
    f32 vertical_step_2C;
    f32 height_delta_30;
    Destination *destination_34;
    Config *config_38;
} Event;

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA88;
extern const f64 lbl_8034AA90;
extern const f32 lbl_8034AA98;
extern const f32 lbl_8034AA9C;
extern const f32 lbl_8034AAA8;
extern const f32 lbl_8034AAAC;
extern const f32 lbl_8034AAB0;
extern const f32 lbl_8034AAB4;
extern const f64 lbl_8034AAB8;
extern const f64 lbl_8034AAC0;
extern const f32 lbl_8034AAC8;
extern const f64 lbl_8034AAD0;
extern const f32 lbl_8034AAD8;

extern void actor_angle_deltas_discard(Root *root);
extern s32 ground_snap_point_surface_id(Vec3f *position);
extern s32 ground_floor_named_mesh(Vec3f *position, void *context, u32 mask, u16 id);
extern void points_to_rotation(Vec3f *start, Vec3f *end, Vec3i *rotation);
extern void actor_sync_collision_list(Owner *owner);
extern void actor_copy_motion_state(Root *root, Owner *owner);
extern s32 actor_route_animation_if_new(s32 index, Owner *owner, f32 speed);
extern Route *route_chain_list_word(Owner *owner, s32 index);
extern f64 fn_802629F0(f64 base, f64 exponent);
extern f64 fn_802623AC(f64 value);
extern s32 fn_8025A1A4(f32 value);
extern void collision_list_update_world(void *resource);
extern f64 __fabs(f64 value);

static inline s32 child_busy(Child *child)
{
    return (child->mode_178 == 1 || child->mode_178 == 3) != 0;
}

s32 script_cmd_jump_arc(Root *root, Event *event)
{
    Child *child;
    Owner *owner;
    s32 active;

    child = root->child_1D8;
    owner = child->owner_008;

    active = child == 0 ? 0 : child_busy(child);
    if (active != 0) {
        return 0;
    }

    owner->prior_position_104.x = owner->position_038.x;
    owner->prior_position_104.y = owner->position_038.y;
    owner->prior_position_104.z = owner->position_038.z;
    owner->prior_rotation_110[0] = owner->rotation_044[0];
    owner->prior_rotation_110[1] = owner->rotation_044[1];
    owner->prior_rotation_110[2] = owner->rotation_044[2];

    switch (owner->state_168) {
    case 0: {
        s32 use_owner_height;
        Vec3i angles;
        Vec3f target;
        f32 height_gap;
        f32 positive_time;
        f32 negative_base;
        f32 negative_time;
        f32 frame_count;

        actor_angle_deltas_discard(root);

        if (lbl_8034AA98 == event->config_38->position_00.x) {
            event->config_38->position_00.x = owner->position_038.x;
        } else {
            owner->position_038.x = event->config_38->position_00.x;
        }
        if (lbl_8034AA98 == event->config_38->position_00.z) {
            event->config_38->position_00.z = owner->position_038.z;
        } else {
            owner->position_038.z = event->config_38->position_00.z;
        }
        if (lbl_8034AA98 == event->config_38->position_00.y) {
            event->config_38->position_00.y = owner->position_038.y;
        } else {
            owner->position_038.y = event->config_38->position_00.y;
        }
        if (lbl_8034AA9C == event->config_38->position_00.y &&
            (event->config_38->collision_28 == 0xFFFFFFFF ||
             event->config_38->collision_28 == 0x7FFFFFFF)) {
            owner->position_038.y = event->config_38->position_00.y;
        }

        switch (event->config_38->collision_28) {
        case -1:
            break;
        case 0x7FFFFFFF:
            event->config_38->collision_28 =
                ground_snap_point_surface_id(&owner->position_038);
            if (owner->height_context_1B8 != 0) {
                ground_floor_named_mesh(
                    &owner->position_038, owner->height_context_1B8,
                    0xFFFF, (u16)event->config_38->collision_28);
            }
            break;
        default:
            if (owner->height_context_1B8 != 0) {
                ground_floor_named_mesh(
                    &owner->position_038, owner->height_context_1B8,
                    0xFFFF, (u16)event->config_38->collision_28);
            }
            break;
        }

        event->destination_34->position_00.x =
            event->config_38->destination_60.x;
        event->destination_34->position_00.y =
            event->config_38->destination_60.y;
        event->destination_34->position_00.z =
            event->config_38->destination_60.z;
        event->destination_34->field_18 = event->config_38->field_48;
        event->destination_34->route_1C = event->config_38->next_route_4C;
        event->destination_34->secondary_20 =
            event->config_38->next_secondary_50;
        event->destination_34->duration_24 =
            event->config_38->next_duration_54;
        event->destination_34->collision_28 =
            event->config_38->destination_collision_88;
        event->destination_34->gate_2C = event->config_38->field_5C;

        target.x = event->destination_34->position_00.x;
        use_owner_height =
            lbl_8034AA98 == event->destination_34->position_00.y ||
            lbl_8034AA9C == event->destination_34->position_00.y;
        target.y = use_owner_height != 0
                       ? owner->position_038.y
                       : event->destination_34->position_00.y;
        target.z = event->destination_34->position_00.z;

        switch (event->destination_34->collision_28) {
        case -1:
            break;
        case 0x7FFFFFFF:
            event->destination_34->collision_28 = ground_snap_point_surface_id(&target);
            if (owner->height_context_1B8 != 0) {
                ground_floor_named_mesh(
                    &target, owner->height_context_1B8, 0xFFFF,
                    (u16)event->destination_34->collision_28);
            }
            break;
        default:
            if (owner->height_context_1B8 != 0) {
                ground_floor_named_mesh(
                    &target, owner->height_context_1B8, 0xFFFF,
                    (u16)event->destination_34->collision_28);
            }
            break;
        }

        event->destination_34->position_00.y = target.y;
        points_to_rotation(&owner->position_038, &target, &angles);
        owner->rotation_044[1] = angles.y;
        if (owner->height_context_1B8 != 0) {
            ground_floor_named_mesh(&owner->position_038,
                        owner->height_context_1B8, 0xFFFF,
                        (u16)event->config_38->collision_28);
        }
        actor_sync_collision_list(owner);

        child->sample_01C = 0;
        child->frame_01A = 0;
        frame_count = (f32)event->config_38->frame_count_58;

        if (event->config_38->height_34 <
                event->destination_34->position_00.y ||
            event->config_38->height_34 < owner->position_038.y) {
            event->config_38->height_34 =
                event->destination_34->position_00.y > owner->position_038.y
                    ? event->destination_34->position_00.y
                    : event->config_38->height_34;
        }
        if (event->destination_34->position_00.y > owner->position_038.y) {
            height_gap = event->config_38->height_34 -
                         event->destination_34->position_00.y;
        } else {
            height_gap =
                event->config_38->height_34 - owner->position_038.y;
        }

        event->height_delta_30 =
            event->destination_34->position_00.y - owner->position_038.y;
        positive_time =
            (f32)fn_802629F0(
                (lbl_8034AAB0 *
                 (height_gap +
                  (f32)__fabs((f64)event->height_delta_30))) /
                    lbl_8034AAB4,
                lbl_8034AAB8);
        negative_base =
            (lbl_8034AAB0 * height_gap) / lbl_8034AAB4;
        negative_time =
            (f32)fn_802629F0(negative_base, lbl_8034AAB8);
        event->duration_24 = negative_time + positive_time;

        if (event->config_38->frame_count_58 == 0x7FFFFFFF) {
            fn_802629F0(owner->position_038.x -
                            event->destination_34->position_00.x,
                        lbl_8034AAC0);
            fn_802629F0(owner->position_038.z -
                            event->destination_34->position_00.z,
                        lbl_8034AAC0);
            frame_count = lbl_8034AAC8 * event->duration_24;
            event->config_38->frame_count_58 =
                fn_8025A1A4((f32)fn_802623AC((f64)frame_count));
        }
        event->step_28 = event->duration_24 / frame_count;

        event->duration_24 =
            lbl_8034AA80 > event->height_delta_30
                ? (f32)fn_802629F0(negative_base, lbl_8034AAB8)
                : (f32)fn_802629F0(
                      (lbl_8034AAB0 *
                       (height_gap +
                        (f32)__fabs((f64)event->height_delta_30))) /
                          lbl_8034AAB4,
                      lbl_8034AAB8);
        event->height_delta_30 =
            event->destination_34->position_00.y > owner->position_038.y
                ? event->destination_34->position_00.y
                : owner->position_038.y;
        event->elapsed_20 = lbl_8034AA80;
        event->vertical_step_2C = lbl_8034AA80;
        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        if (owner->field_1BC != 0) {
            collision_list_update_world(owner->field_1BC);
        }
        owner->state_168 = 1;
        /* fall through */
    }
    case 1: {
        s32 index = event->config_38->route_1C;
        f32 speed;
        owner->index_170 = index;
        if (lbl_8034AA98 == event->config_38->duration_24) {
            speed = lbl_8034AA88;
        } else {
            speed = event->config_38->duration_24;
        }
        if (lbl_8034AA80 == speed) {
            owner->state_168 = 3;
            break;
        }
        speed = lbl_8034AA88 / speed;

        if (index == 0xFFFFFFFF) {
            owner->previous_F0 = owner->current_E8;
            owner->previous_phase_1A0 = owner->phase_18C;
            owner->current_E8 = 0;
            owner->phase_18C = lbl_8034AA80;
            owner->speed_190 = lbl_8034AA80;
            owner->active_19C = 1;
            owner->changed_198 = 1;
        } else if (index == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, owner, speed);
        } else {
            actor_route_animation_if_new(index, owner, speed);
        }

        index = event->config_38->secondary_20;
        if (index == 0x7FFFFFFF) {
            owner->previous_F4 = owner->current_EC;
            owner->current_EC = 0;
        } else {
            Route *route = route_chain_list_word(owner, index);
            if (route != owner->current_EC) {
                owner->previous_F4 = owner->current_EC;
                owner->current_EC = route;
            }
        }
        if (owner->current_E8 == 0) {
            owner->state_168 = 3;
        } else {
            owner->state_168 = 2;
        }
        /* fall through */
    }
    case 2: {
        s32 index = event->config_38->route_1C;
        if (index == 0x7FFFFFFF) {
            owner->phase_18C = lbl_8034AA80;
        } else if (index == 0x7FFFFFFE) {
            owner->phase_18C =
                (f32)owner->current_E8->count_04 - lbl_8034AA88;
        }
        if (lbl_8034AA80 < owner->speed_190) {
            if (owner->phase_18C >=
                (f32)owner->current_E8->count_04 - lbl_8034AAAC) {
                owner->speed_190 = lbl_8034AA80;
                owner->state_168 = 3;
                break;
            }
            if (owner->phase_18C + owner->speed_190 >
                (f32)owner->current_E8->count_04 - lbl_8034AA88) {
                event->config_38->route_1C = 0x7FFFFFFE;
            }
        } else {
            if (owner->phase_18C <
                (f32)__fabs((f64)owner->speed_190)) {
                if (lbl_8034AA80 != owner->phase_18C) {
                    event->config_38->route_1C = 0x7FFFFFFF;
                } else {
                    owner->speed_190 = lbl_8034AA80;
                    owner->state_168 = 3;
                    break;
                }
            } else if (owner->phase_18C + owner->speed_190 <
                       lbl_8034AA80) {
                event->config_38->route_1C = 0x7FFFFFFF;
            }
        }
        break;
    }
    case 3: {
        s32 index = event->config_38->next_route_4C;
        f32 speed;
        owner->index_170 = index;
        if (lbl_8034AA98 == event->config_38->next_duration_54) {
            speed = lbl_8034AA88;
        } else {
            speed = event->config_38->next_duration_54;
        }
        if (lbl_8034AA80 != speed) {
            speed = lbl_8034AA88 / speed;
        }
        if (index == 0xFFFFFFFF) {
            owner->previous_F0 = owner->current_E8;
            owner->previous_phase_1A0 = owner->phase_18C;
            owner->current_E8 = 0;
            owner->phase_18C = lbl_8034AA80;
            owner->speed_190 = lbl_8034AA80;
            owner->active_19C = 1;
            owner->changed_198 = 1;
        } else if (index == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, owner, speed);
        } else {
            actor_route_animation_if_new(index, owner, speed);
        }
        index = event->config_38->next_secondary_50;
        if (index == 0x7FFFFFFF) {
            owner->previous_F4 = owner->current_EC;
            owner->current_EC = 0;
        } else {
            Route *route = route_chain_list_word(owner, index);
            if (route != owner->current_EC) {
                owner->previous_F4 = owner->current_EC;
                owner->current_EC = route;
            }
        }
        owner->state_168 = 4;
        /* fall through */
    }
    case 4:
        if ((u32)(s32)child->frame_01A > event->config_38->frame_count_58) {
            owner->position_038.x = event->destination_34->position_00.x;
            owner->position_038.y = event->destination_34->position_00.y;
            owner->position_038.z = event->destination_34->position_00.z;
            if (event->destination_34->collision_28 != 0xFFFFFFFF &&
                owner->height_context_1B8 != 0) {
                ground_floor_named_mesh(&owner->position_038,
                            owner->height_context_1B8, 0xFFFF,
                            (u16)event->destination_34->collision_28);
            }
            actor_sync_collision_list(owner);
            owner->state_168 = 5;
            break;
        }

        if (child->frame_01A != 0) {
            f32 eased;
            f64 distance;
            event->elapsed_20 += event->step_28;
            distance = __fabs(event->elapsed_20 - event->duration_24);
            eased = (f32)fn_802629F0((f32)distance, lbl_8034AAD0);
            event->vertical_step_2C =
                lbl_8034AAD8 * (lbl_8034AAB4 * eased);
            owner->position_038.x +=
                (event->destination_34->position_00.x -
                 event->config_38->position_00.x) /
                (f32)event->config_38->frame_count_58;
            owner->position_038.z +=
                (event->destination_34->position_00.z -
                 event->config_38->position_00.z) /
                (f32)event->config_38->frame_count_58;
            owner->position_038.y =
                event->config_38->height_34 - event->vertical_step_2C;
        }
        actor_sync_collision_list(owner);
        child->frame_01A++;
        owner->saved_position_24C.x = owner->position_038.x;
        owner->saved_position_24C.y = owner->position_038.y;
        owner->saved_position_24C.z = owner->position_038.z;
        break;

    case 5: {
        s32 index = event->config_38->final_route_7C;
        f32 speed;
        owner->index_170 = index;
        if (lbl_8034AA98 == event->config_38->final_duration_84) {
            speed = lbl_8034AA88;
        } else {
            speed = event->config_38->final_duration_84;
        }
        if (lbl_8034AA80 == speed) {
            owner->speed_190 = lbl_8034AA80;
            owner->state_168 = 7;
            break;
        }
        speed = lbl_8034AA88 / speed;
        if (index == 0xFFFFFFFF) {
            owner->previous_F0 = owner->current_E8;
            owner->previous_phase_1A0 = owner->phase_18C;
            owner->current_E8 = 0;
            owner->phase_18C = lbl_8034AA80;
            owner->speed_190 = lbl_8034AA80;
            owner->active_19C = 1;
            owner->changed_198 = 1;
        } else if (index == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, owner, speed);
        } else {
            actor_route_animation_if_new(index, owner, speed);
        }
        index = event->config_38->final_secondary_80;
        if (index == 0x7FFFFFFF) {
            owner->previous_F4 = owner->current_EC;
            owner->current_EC = 0;
        } else {
            Route *route = route_chain_list_word(owner, index);
            if (route != owner->current_EC) {
                owner->previous_F4 = owner->current_EC;
                owner->current_EC = route;
            }
        }
        if (owner->current_E8 == 0) {
            owner->state_168 = 7;
        } else {
            event->config_38->route_1C = 0;
            owner->state_168 = 6;
        }
        /* fall through */
    }
    case 6:
        if (event->config_38->route_1C == 0x7FFFFFFF) {
            owner->phase_18C = lbl_8034AA80;
        } else if (event->config_38->route_1C == 0x7FFFFFFE) {
            owner->phase_18C =
                (f32)owner->current_E8->count_04 - lbl_8034AA88;
        }
        if (lbl_8034AA80 < owner->speed_190) {
            if (owner->phase_18C >=
                (f32)owner->current_E8->count_04 - lbl_8034AAAC) {
                owner->speed_190 = lbl_8034AA80;
                owner->state_168 = 7;
                break;
            }
            if (owner->phase_18C + owner->speed_190 >
                (f32)owner->current_E8->count_04 - lbl_8034AA88) {
                event->config_38->route_1C = 0x7FFFFFFE;
            }
        } else {
            if (owner->phase_18C <
                (f32)__fabs((f64)owner->speed_190)) {
                if (lbl_8034AA80 != owner->phase_18C) {
                    event->config_38->route_1C = 0x7FFFFFFF;
                } else {
                    owner->speed_190 = lbl_8034AA80;
                    owner->state_168 = 7;
                }
            } else if (owner->phase_18C + owner->speed_190 <
                       lbl_8034AA80) {
                event->config_38->route_1C = 0x7FFFFFFF;
            }
        }
        break;

    case 7:
        actor_copy_motion_state(root, owner);
        return 0;
    default:
        break;
    }

    actor_copy_motion_state(root, owner);
    return 1;
}
