typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef f32 Mtx[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct RouteAngles {
    u8 pad_00;
    u8 x;
    u8 y;
    u8 z;
} RouteAngles;

typedef struct RouteResource {
    u8 kind_00;
    u8 pad_01;
    u8 count_02;
    u8 pad_03;
    s32 active_04;
    u32 durations_08[9];
    u32 total_2c;
    Vec3 positions_30[27];
    f32 u_174[9];
    f32 v_198[9];
    RouteAngles angles_1bc[9];
} RouteResource;

typedef struct RouteKey {
    f32 x;
    f32 y;
    f32 z;
    f32 ax;
    f32 ay;
    f32 az;
    u32 duration_18;
    f32 u;
    f32 v;
} RouteKey;

typedef struct RouteRuntime {
    u8 pad_0000[0xC68];
    u32 active_C68[7];
    u16 counts_C84[8];
    u32 remaining_C94[7];
    u32 end_CB0[7];
    RouteKey keys_CCC[7][8];
    u32 enabled_14AC[7];
    u8 values_14C8[8];
    s32 valid_14D0[7];
    Vec3 positions_14EC[7];
} RouteRuntime;

typedef struct SelectorRecord {
    u8 pad_00[8];
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
} SelectorRecord;

typedef struct SelectorBank {
    u8 pad_000[0x168];
    SelectorRecord saved_168[5];
} SelectorBank;

typedef struct RouteConstants {
    u8 pad_00[0x30];
    Vec3 origin_30;
    Vec3 origin_3C;
    Vec3 position_48;
} RouteConstants;

typedef struct RouteSettings {
    u8 pad_00[0x44];
    u32 start_active_44;
    u8 pad_48[0x08];
    u32 loop_50;
    u32 has_value_54;
    u32 value_58;
    f32 angle_scale_5C;
    u32 use_path_60;
} RouteSettings;

typedef struct RouteParameters {
    u32 version_00;
    RouteSettings settings_04;
} RouteParameters;

typedef struct RouteContext {
    u8 pad_00[0x10];
    RouteParameters *parameters_10;
} RouteContext;

typedef struct RoutePath {
    u8 pad_00[4];
    u32 count_04;
} RoutePath;

typedef struct Attached {
    u8 pad_000[0x1A0];
    u32 field_1A0;
    u8 pad_1A4[0x260 - 0x1A4];
    void (*callback_260)(void);
    u8 pad_264[0x31C - 0x264];
    void (*callback_31C)(void);
} Attached;

typedef struct RouteOwner {
    u8 pad_000[0x38];
    Vec3 position_38;
    u8 pad_044[0xE8 - 0x44];
    RoutePath *path_E8;
    u8 pad_0EC[0x18C - 0xEC];
    f32 frame_18C;
    f32 frame_step_190;
    u8 pad_194[0x1C8 - 0x194];
    RouteContext *context_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    Attached *attached_1D8;
    u8 pad_1DC[0x1FA - 0x1DC];
    s8 start_1FA;
    s8 stop_1FB;
    s16 timer_1FC;
    u8 pad_1FE[0x20C - 0x1FE];
    s32 rotation_20C[3];
    u8 pad_218[0x24C - 0x218];
    Vec3 origin_24C;
    u8 pad_258[4];
    RouteResource *resource_25C;
    void *field_260;
    void *field_264;
    u8 pad_268[4];
    u8 field_26C;
} RouteOwner;

typedef struct RouteTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 field_1B;
    u8 pad_1C[0x24 - 0x1C];
    RouteOwner *owner_24;
} RouteTask;

extern RouteConstants effect_children_vector_constants;
extern RouteRuntime field_script_state;
extern SelectorBank scene_lights;
extern const f32 lbl_80348F70;
extern const f32 lbl_80348F80;

extern f32 alpha_to_unit_float(u8 value);
extern void effect_object_resolve_placement(RouteOwner *owner);
extern void particle_emitter_callback13(void);
extern void effect_callback0_empty(void);
extern void effect_attach_update(RouteOwner *owner, Attached *attached);
extern void effect_attach_apply_if_fixed(RouteOwner *owner);
extern void light_track_position_now(s32 route, Vec3 *position, f32 *extra);
extern void effect_keyframe_track_restart(RouteOwner *owner);
extern void route_task_release(RouteTask *task);
extern s32 script_actor_step(RouteOwner *owner);
extern void actor_script_state_free(RouteOwner *owner);
extern s32 actor_script_state_create(RouteTask *task);
extern s32 actor_poll_sync_record(RouteOwner *owner);
extern s32 pose_link_active(RouteOwner *owner);
extern void scene_light_set_numbered(s32 route, s32 selector, f32 x, f32 y, f32 z, f32 u, f32 v, f32 ax, f32 ay, f32 az);
extern void scene_light_set_directional(s32 selector, f32 x, f32 y, f32 z, f32 ax, f32 ay, f32 az);
extern void scene_light_set_colour(s32 selector, f32 ax, f32 ay, f32 az);
extern void scene_light_set_point(s32 selector, f32 x, f32 y, f32 z, f32 u, f32 v, f32 ax, f32 ay, f32 az);
extern void arena_free_list0(void *resource);
extern u16 motion_drive_targets_from_path(RoutePath *path, Vec3 *current, f32 frame, Vec3 *next);
extern void render_matrix_transform_point(Mtx matrix, Vec3 *input, Vec3 *output);
extern void render_matrix_rotate_zyx(Mtx matrix, s32 x, s32 y, s32 z);
extern void render_matrix_translate(Mtx matrix, f32 x, f32 y, f32 z);
extern void render_matrix_set_identity(Mtx matrix);

void light_track_effect_task(RouteTask *task)
{
    Mtx path_matrix;
    Mtx route_matrix;
    Vec3 current;
    Vec3 next;
    Vec3 path_origin;
    Vec3 route_position;
    Vec3 route_origin;
    Vec3 position;
    f32 extra[2];
    RouteOwner *owner;
    s32 is_route;
    s32 count;
    RouteSettings *settings;
    RouteConstants *constants;
    RouteResource *resource;
    s32 slot;
    s32 route;
    s32 i;
    f32 scale;
    Attached *attached;

    owner = task->owner_24;
    constants = &effect_children_vector_constants;
    is_route = 0;
    settings = &owner->context_1C8->parameters_10->settings_04;
    if (task->flags_18 & 0x20) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
        task->field_1B = 0xFA;
        owner->field_26C = 1;
        if (owner->context_1C8->parameters_10->version_00 < 27) {
            task->state_19 = 4;
            break;
        }
        actor_script_state_create(task);
        attached = owner->attached_1D8;
        if (attached != 0) {
            attached->field_1A0 = 0;
            attached->callback_260 = effect_callback0_empty;
            attached->callback_31C = particle_emitter_callback13;
        }
        effect_attach_apply_if_fixed(owner);
        if (settings->start_active_44 == 1) {
            task->owner_24->start_1FA = 1;
            task->state_19 = 2;
        } else {
            task->state_19 = 1;
        }
    case 1:
        if (owner->stop_1FB == 1) {
            resource = owner->resource_25C;
            if (resource != 0) {
                switch (resource->kind_00) {
                case 0:
                    field_script_state.active_C68[1] = 0;
                    if (resource->active_04 != 0) {
                        scene_light_set_colour(1, field_script_state.keys_CCC[1][0].ax, field_script_state.keys_CCC[1][0].ay,
                                    field_script_state.keys_CCC[1][0].az);
                    }
                    break;
                case 1:
                    field_script_state.active_C68[2] = 0;
                    if (resource->active_04 != 0) {
                        scene_light_set_directional(1, field_script_state.keys_CCC[2][0].x, field_script_state.keys_CCC[2][0].y,
                                    field_script_state.keys_CCC[2][0].z, field_script_state.keys_CCC[2][0].ax,
                                    field_script_state.keys_CCC[2][0].ay, field_script_state.keys_CCC[2][0].az);
                    }
                    break;
                case 5:
                    field_script_state.active_C68[0] = 0;
                    if (resource->active_04 != 0) {
                        scene_light_set_point(1, field_script_state.keys_CCC[0][0].x, field_script_state.keys_CCC[0][0].y,
                                    field_script_state.keys_CCC[0][0].z, field_script_state.keys_CCC[0][0].u,
                                    field_script_state.keys_CCC[0][0].v, field_script_state.keys_CCC[0][0].ax,
                                    field_script_state.keys_CCC[0][0].ay, field_script_state.keys_CCC[0][0].az);
                    }
                    break;
                default:
                    field_script_state.active_C68[resource->kind_00 + 2] = 0;
                    scene_light_set_numbered(resource->kind_00 - 1, 0, scene_lights.saved_168[resource->kind_00 - 2U].x0,
                                scene_lights.saved_168[resource->kind_00 - 2U].y0,
                                scene_lights.saved_168[resource->kind_00 - 2U].z0,
                                scene_lights.saved_168[resource->kind_00 - 2U].x1,
                                scene_lights.saved_168[resource->kind_00 - 2U].y1,
                                scene_lights.saved_168[resource->kind_00 - 2U].z1,
                                scene_lights.saved_168[resource->kind_00 - 2U].x2,
                                scene_lights.saved_168[resource->kind_00 - 2U].y2);
                    break;
                }
            }
            owner->stop_1FB = 0;
        }
        if (script_actor_step(owner) == 0 || actor_poll_sync_record(owner) != 1) {
            break;
        }
        task->owner_24->start_1FA = 1;
        task->state_19 = 2;
    case 2:
        effect_attach_update(owner, owner->attached_1D8);
        if (script_actor_step(owner) != 0 && actor_poll_sync_record(owner) == 2) {
            task->owner_24->stop_1FB = 1;
            task->state_19 = 1;
            break;
        }
        effect_object_resolve_placement(owner);
        if (owner->start_1FA == 1) {
            effect_keyframe_track_restart(owner);
            resource = owner->resource_25C;
            switch (resource->kind_00) {
            case 0:
                count = field_script_state.counts_C84[1] = resource->count_02;
                field_script_state.remaining_C94[1] = 0;
                field_script_state.keys_CCC[1][0].ax = alpha_to_unit_float(resource->angles_1bc[0].x);
                field_script_state.keys_CCC[1][0].ay = alpha_to_unit_float(resource->angles_1bc[0].y);
                field_script_state.keys_CCC[1][0].az = alpha_to_unit_float(resource->angles_1bc[0].z);
                for (i = 0; i < count - 1; i++) {
                    field_script_state.keys_CCC[1][i + 1].ax = alpha_to_unit_float(resource->angles_1bc[i + 1].x);
                    field_script_state.keys_CCC[1][i + 1].ay = alpha_to_unit_float(resource->angles_1bc[i + 1].y);
                    field_script_state.keys_CCC[1][i + 1].az = alpha_to_unit_float(resource->angles_1bc[i + 1].z);
                    field_script_state.keys_CCC[1][i].duration_18 = resource->durations_08[i];
                }
                field_script_state.keys_CCC[1][count - 1].duration_18 = resource->durations_08[0];
                field_script_state.end_CB0[1] = resource->total_2c;
                if (count == 2) {
                    field_script_state.active_C68[1] = 0;
                    scene_light_set_colour(1, field_script_state.keys_CCC[1][1].ax, field_script_state.keys_CCC[1][1].ay,
                                field_script_state.keys_CCC[1][1].az);
                } else {
                    field_script_state.active_C68[1] = 1;
                }
                owner->timer_1FC = resource->total_2c - resource->durations_08[0] + 1;
                break;
            case 1:
                count = field_script_state.counts_C84[2] = resource->count_02;
                field_script_state.remaining_C94[2] = 0;
                field_script_state.keys_CCC[2][0].ax = alpha_to_unit_float(resource->angles_1bc[0].x);
                field_script_state.keys_CCC[2][0].ay = alpha_to_unit_float(resource->angles_1bc[0].y);
                field_script_state.keys_CCC[2][0].az = alpha_to_unit_float(resource->angles_1bc[0].z);
                field_script_state.keys_CCC[2][0].x = resource->positions_30[0].x;
                field_script_state.keys_CCC[2][0].y = resource->positions_30[0].y;
                field_script_state.keys_CCC[2][0].z = resource->positions_30[0].z;
                for (i = 0; i < count - 1; i++) {
                    field_script_state.keys_CCC[2][i + 1].ax = alpha_to_unit_float(resource->angles_1bc[i + 1].x);
                    field_script_state.keys_CCC[2][i + 1].ay = alpha_to_unit_float(resource->angles_1bc[i + 1].y);
                    field_script_state.keys_CCC[2][i + 1].az = alpha_to_unit_float(resource->angles_1bc[i + 1].z);
                    field_script_state.keys_CCC[2][i + 1].x = resource->positions_30[i + 1].x;
                    field_script_state.keys_CCC[2][i + 1].y = resource->positions_30[i + 1].y;
                    field_script_state.keys_CCC[2][i + 1].z = resource->positions_30[i + 1].z;
                    field_script_state.keys_CCC[2][i].duration_18 = resource->durations_08[i];
                }
                field_script_state.keys_CCC[2][count - 1].duration_18 = resource->durations_08[0];
                field_script_state.end_CB0[2] = resource->total_2c;
                if (count == 2) {
                    field_script_state.active_C68[2] = 0;
                    scene_light_set_directional(1, field_script_state.keys_CCC[2][1].x, field_script_state.keys_CCC[2][1].y,
                                field_script_state.keys_CCC[2][1].z, field_script_state.keys_CCC[2][1].ax,
                                field_script_state.keys_CCC[2][1].ay, field_script_state.keys_CCC[2][1].az);
                } else {
                    field_script_state.active_C68[2] = 1;
                }
                owner->timer_1FC = resource->total_2c - resource->durations_08[0] + 1;
                break;
            case 5:
                scale = settings->angle_scale_5C;
                if (lbl_80348F80 == scale) {
                    scale = lbl_80348F70;
                }
                count = field_script_state.counts_C84[0] = resource->count_02;
                field_script_state.remaining_C94[0] = 0;
                field_script_state.keys_CCC[0][0].u = resource->u_174[0];
                field_script_state.keys_CCC[0][0].v = resource->v_198[0];
                field_script_state.keys_CCC[0][0].x = resource->positions_30[0].x;
                field_script_state.keys_CCC[0][0].y = resource->positions_30[0].y;
                field_script_state.keys_CCC[0][0].z = resource->positions_30[0].z;
                field_script_state.keys_CCC[0][0].ax = scale * alpha_to_unit_float(resource->angles_1bc[0].x);
                field_script_state.keys_CCC[0][0].ay = scale * alpha_to_unit_float(resource->angles_1bc[0].y);
                field_script_state.keys_CCC[0][0].az = scale * alpha_to_unit_float(resource->angles_1bc[0].z);
                for (i = 0; i < count - 1; i++) {
                    field_script_state.keys_CCC[0][i + 1].u = resource->u_174[i + 1];
                    field_script_state.keys_CCC[0][i + 1].v = resource->v_198[i + 1];
                    field_script_state.keys_CCC[0][i + 1].x = resource->positions_30[i + 1].x;
                    field_script_state.keys_CCC[0][i + 1].y = resource->positions_30[i + 1].y;
                    field_script_state.keys_CCC[0][i + 1].z = resource->positions_30[i + 1].z;
                    field_script_state.keys_CCC[0][i + 1].ax = scale * alpha_to_unit_float(resource->angles_1bc[i + 1].x);
                    field_script_state.keys_CCC[0][i + 1].ay = scale * alpha_to_unit_float(resource->angles_1bc[i + 1].y);
                    field_script_state.keys_CCC[0][i + 1].az = scale * alpha_to_unit_float(resource->angles_1bc[i + 1].z);
                    field_script_state.keys_CCC[0][i].duration_18 = resource->durations_08[i];
                }
                field_script_state.keys_CCC[0][count - 1].duration_18 = resource->durations_08[0];
                field_script_state.end_CB0[0] = resource->total_2c;
                if (count == 2) {
                    field_script_state.active_C68[0] = 0;
                    scene_light_set_point(1, field_script_state.keys_CCC[0][1].x, field_script_state.keys_CCC[0][1].y,
                                field_script_state.keys_CCC[0][1].z, field_script_state.keys_CCC[0][1].u,
                                field_script_state.keys_CCC[0][1].v, field_script_state.keys_CCC[0][1].ax,
                                field_script_state.keys_CCC[0][1].ay, field_script_state.keys_CCC[0][1].az);
                } else {
                    field_script_state.active_C68[0] = 1;
                }
                owner->timer_1FC = resource->total_2c - resource->durations_08[0];
                break;
            default:
                scale = settings->angle_scale_5C;
                if (lbl_80348F80 == scale) {
                    scale = lbl_80348F70;
                }
                route = resource->kind_00 - 1;
                count = field_script_state.counts_C84[route + 3] = resource->count_02;
                field_script_state.remaining_C94[route + 3] = 0;
                field_script_state.keys_CCC[route + 3][0].u = resource->u_174[0];
                field_script_state.keys_CCC[route + 3][0].v = resource->v_198[0];
                field_script_state.keys_CCC[route + 3][0].x = resource->positions_30[0].x;
                field_script_state.keys_CCC[route + 3][0].y = resource->positions_30[0].y;
                field_script_state.keys_CCC[route + 3][0].z = resource->positions_30[0].z;
                field_script_state.keys_CCC[route + 3][0].ax = scale * alpha_to_unit_float(resource->angles_1bc[0].x);
                field_script_state.keys_CCC[route + 3][0].ay = scale * alpha_to_unit_float(resource->angles_1bc[0].y);
                field_script_state.keys_CCC[route + 3][0].az = scale * alpha_to_unit_float(resource->angles_1bc[0].z);
                for (i = 0; i < count - 1; i++) {
                    field_script_state.keys_CCC[route + 3][i + 1].u = resource->u_174[i + 1];
                    field_script_state.keys_CCC[route + 3][i + 1].v = resource->v_198[i + 1];
                    field_script_state.keys_CCC[route + 3][i + 1].x = resource->positions_30[i + 1].x;
                    field_script_state.keys_CCC[route + 3][i + 1].y = resource->positions_30[i + 1].y;
                    field_script_state.keys_CCC[route + 3][i + 1].z = resource->positions_30[i + 1].z;
                    field_script_state.keys_CCC[route + 3][i + 1].ax = scale * alpha_to_unit_float(resource->angles_1bc[i + 1].x);
                    field_script_state.keys_CCC[route + 3][i + 1].ay = scale * alpha_to_unit_float(resource->angles_1bc[i + 1].y);
                    field_script_state.keys_CCC[route + 3][i + 1].az = scale * alpha_to_unit_float(resource->angles_1bc[i + 1].z);
                    field_script_state.keys_CCC[route + 3][i].duration_18 = resource->durations_08[i];
                }
                field_script_state.remaining_C94[route + 3] = resource->durations_08[0];
                field_script_state.keys_CCC[route + 3][count - 1].duration_18 = resource->durations_08[0];
                field_script_state.end_CB0[route + 3] = resource->total_2c;
                if (count == 2) {
                    field_script_state.active_C68[route + 3] = 0;
                    scene_light_set_numbered(route, 1, field_script_state.keys_CCC[route + 3][1].x,
                                field_script_state.keys_CCC[route + 3][1].y, field_script_state.keys_CCC[route + 3][1].z,
                                field_script_state.keys_CCC[route + 3][1].u, field_script_state.keys_CCC[route + 3][1].v,
                                field_script_state.keys_CCC[route + 3][1].ax, field_script_state.keys_CCC[route + 3][1].ay,
                                field_script_state.keys_CCC[route + 3][1].az);
                } else {
                    field_script_state.active_C68[route + 3] = 1;
                }
                owner->timer_1FC = resource->total_2c - resource->durations_08[0];
                break;
            }
            owner->start_1FA = 0;
        }

        resource = owner->resource_25C;
        switch (resource->kind_00) {
        case 0:
            slot = 1;
            break;
        case 1:
            slot = 2;
            break;
        case 5:
            slot = 0;
            break;
        default:
            slot = resource->kind_00 + 2;
            is_route = 1;
            break;
        }

        if (settings->has_value_54 == 1) {
            field_script_state.enabled_14AC[slot] = 1;
            field_script_state.values_14C8[slot] = settings->value_58;
        } else {
            field_script_state.enabled_14AC[slot] = 0;
        }

        if (pose_link_active(owner) == 1) {
            field_script_state.valid_14D0[slot] = 1;
            field_script_state.positions_14EC[slot] = owner->origin_24C;
        } else {
            field_script_state.valid_14D0[slot] = 0;
        }

        if (settings->use_path_60 == 1 && owner->path_E8 != 0) {
            path_origin = constants->origin_30;
            if (motion_drive_targets_from_path(owner->path_E8, &current, owner->frame_18C, &next) & 1) {
                if (pose_link_active(owner) == 1) {
                    render_matrix_set_identity(path_matrix);
                    render_matrix_translate(path_matrix, owner->origin_24C.x, owner->origin_24C.y, owner->origin_24C.z);
                    render_matrix_rotate_zyx(path_matrix, owner->rotation_20C[0], owner->rotation_20C[1],
                                owner->rotation_20C[2]);
                    render_matrix_translate(path_matrix, current.x, current.y, current.z);
                    render_matrix_transform_point(path_matrix, &path_origin, &current);
                }
                field_script_state.valid_14D0[slot] = 1;
                field_script_state.positions_14EC[slot] = current;
            }
            owner->frame_18C = owner->frame_18C + owner->frame_step_190;
            if (lbl_80348F80 > owner->frame_step_190) {
                if (lbl_80348F80 > owner->frame_18C) {
                    owner->frame_18C = (f32)owner->path_E8->count_04 - lbl_80348F70;
                }
            } else if (owner->frame_18C > (f32)owner->path_E8->count_04 - lbl_80348F70) {
                owner->frame_18C = lbl_80348F80;
            }
        } else {
            route_origin = constants->origin_3C;
            if (pose_link_active(owner) == 1) {
                render_matrix_set_identity(route_matrix);
                light_track_position_now(resource->kind_00 - 1, &route_position, 0);
                render_matrix_translate(route_matrix, owner->origin_24C.x, owner->origin_24C.y, owner->origin_24C.z);
                render_matrix_rotate_zyx(route_matrix, owner->rotation_20C[0], owner->rotation_20C[1],
                            owner->rotation_20C[2]);
                render_matrix_translate(route_matrix, route_position.x, route_position.y, route_position.z);
                render_matrix_transform_point(route_matrix, &route_origin, &route_position);
                field_script_state.valid_14D0[slot] = 1;
                field_script_state.positions_14EC[slot] = route_position;
            }
        }

        if (is_route) {
            position = constants->position_48;
            light_track_position_now(resource->kind_00 - 1, &position, extra);
            if (field_script_state.valid_14D0[slot] == 1 && resource->kind_00 > 1) {
                position = field_script_state.positions_14EC[slot];
            }
            owner->position_38 = position;
        }

        if (owner->timer_1FC == 0) {
            if (settings->loop_50 == 1) {
                owner->timer_1FC = resource->total_2c - resource->durations_08[0];
            } else {
                switch (resource->kind_00) {
                case 0:
                    field_script_state.active_C68[1] = 0;
                    break;
                case 1:
                    field_script_state.active_C68[2] = 0;
                    break;
                case 5:
                    field_script_state.active_C68[0] = 0;
                    break;
                default:
                    field_script_state.active_C68[resource->kind_00 + 2] = 0;
                    scene_light_set_numbered(resource->kind_00 - 1, 0, scene_lights.saved_168[resource->kind_00 - 2U].x0,
                                scene_lights.saved_168[resource->kind_00 - 2U].y0,
                                scene_lights.saved_168[resource->kind_00 - 2U].z0,
                                scene_lights.saved_168[resource->kind_00 - 2U].x1,
                                scene_lights.saved_168[resource->kind_00 - 2U].y1,
                                scene_lights.saved_168[resource->kind_00 - 2U].z1,
                                scene_lights.saved_168[resource->kind_00 - 2U].x2,
                                scene_lights.saved_168[resource->kind_00 - 2U].y2);
                    break;
                }
                task->owner_24->stop_1FB = 1;
                task->state_19 = 1;
            }
        }
        owner->timer_1FC--;
        break;
    case 3:
    case 0xFF:
        resource = owner->resource_25C;
        if (resource != 0) {
            switch (resource->kind_00) {
            case 0:
                field_script_state.active_C68[1] = 0;
                break;
            case 1:
                field_script_state.active_C68[2] = 0;
                break;
            case 5:
                field_script_state.active_C68[0] = 0;
                scene_light_set_point(1, field_script_state.keys_CCC[0][0].x, field_script_state.keys_CCC[0][0].y,
                            field_script_state.keys_CCC[0][0].z, field_script_state.keys_CCC[0][0].u,
                            field_script_state.keys_CCC[0][0].v, field_script_state.keys_CCC[0][0].ax,
                            field_script_state.keys_CCC[0][0].ay, field_script_state.keys_CCC[0][0].az);
                break;
            default:
                field_script_state.active_C68[resource->kind_00 + 2] = 0;
                scene_light_set_numbered(resource->kind_00 - 1, 0, scene_lights.saved_168[resource->kind_00 - 2U].x0,
                            scene_lights.saved_168[resource->kind_00 - 2U].y0,
                            scene_lights.saved_168[resource->kind_00 - 2U].z0,
                            scene_lights.saved_168[resource->kind_00 - 2U].x1,
                            scene_lights.saved_168[resource->kind_00 - 2U].y1,
                            scene_lights.saved_168[resource->kind_00 - 2U].z1,
                            scene_lights.saved_168[resource->kind_00 - 2U].x2,
                            scene_lights.saved_168[resource->kind_00 - 2U].y2);
                break;
            }
        }
        if (owner->resource_25C != 0) {
            if (owner->resource_25C != 0) {
                arena_free_list0(owner->resource_25C);
            }
            owner->resource_25C = 0;
        }
        owner->field_264 = 0;
        owner->field_260 = 0;
        owner->resource_25C = 0;
        actor_script_state_free(owner);
        route_task_release(task);
        break;
    case 4:
        if (owner->context_1C8->parameters_10->version_00 >= 27) {
            task->state_19 = 0;
        }
        break;
    case 5:
    default:
        break;
    }
}
