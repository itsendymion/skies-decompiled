typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct Task Task;

typedef struct ChildPayload {
    Task *owner_00;
    void *render_object_04;
    void *resource_08;
    void *model_0C;
    void *animation_10;
    Vec3 *position_14;
    Vec3 offset_18;
    Vec3 motion_24;
    f32 motion_bound_30;
    s32 *rotation_source_34;
    s32 rotation_38[3];
    Vec3 scale_44;
    f32 progress_50;
    f32 progress_step_54;
    f32 proximity_58;
    f32 random_amplitude_5C;
    void *completion_handle_60;
    s32 field_64;
    s32 countdown_68;
    s32 trigger_frame_6C;
    s32 field_70;
    s32 motion_mode_74;
    s32 record_id_78;
    s32 outcome_7C;
    s32 *time_offset_80;
    s32 *signal_84;
} ChildPayload;

struct Task {
    void *callback_00;
    Task *next_04;
    Task *parent_08;
    void *context_0C;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 mode_1A;
    u8 child_count_1B;
    u32 field_1C;
    f32 field_20;
    ChildPayload *payload_24;
    u8 pad_28[0x18];
};

typedef struct PointerList {
    s32 count_00;
    void *item_04;
    void *item_08;
    void *item_0C;
    void *item_10;
} PointerList;

typedef struct FishOptions {
    u32 option_count_00;
    s32 child_count_04;
    s32 proximity_08;
    s32 normal_motion_mode_0C;
    s32 normal_field_64_10;
    s32 motion_bound_14;
    s32 random_y_extent_18;
    s32 random_xz_extent_1C;
    s32 special_field_70_20;
    s32 special_enabled_24;
    s32 special_trigger_frame_28;
    s32 acceleration_randomizer_2C;
    s32 normal_record_id_30;
    s32 special_record_id_34;
} FishOptions;

typedef struct CompletionFinal {
    void *handle_00;
} CompletionFinal;

typedef struct CompletionHolder {
    u8 pad_00[0x0C];
    CompletionFinal *final_0C;
} CompletionHolder;

typedef struct CompletionBranches {
    u8 pad_00[0x08];
    CompletionHolder *normal_08;
    u8 pad_0C[0x08];
    CompletionHolder *special_14;
} CompletionBranches;

typedef struct CompletionResources {
    CompletionBranches *branches_00;
} CompletionResources;

typedef struct Controller {
    u8 pad_00[0x10];
    FishOptions *options_10;
    void *resource_list_14;
    u8 pad_18[0x04];
    PointerList *animation_list_1C;
    CompletionResources *completion_20;
} Controller;

typedef struct Gate {
    s32 value_00;
} Gate;

typedef struct ParentPayload {
    u8 pad_000[0x38];
    Vec3 position_038;
    s32 rotation_044[3];
    u8 pad_050[0x94];
    void *render_source_0E4;
    u8 pad_0E8[0x04];
    void *selected_animation_0EC;
    u8 pad_0F0[0x10];
    void *resource_100;
    Vec3 saved_position_104;
    u8 pad_110[0x5A];
    u8 map_x_16A;
    u8 map_z_16B;
    u8 pad_16C[0x5C];
    Controller *controller_1C8;
    u8 pad_1CC[0x20];
    s8 resources_active_1EC;
    u8 pad_1ED[0x1F];
    s32 time_offset_20C;
    s32 child_signal_210;
    u8 pad_214[0x38];
    f32 velocity_x_24C;
    f32 velocity_z_250;
    f32 acceleration_x_254;
    f32 acceleration_z_258;
    u8 pad_25C[0x04];
    Gate *gate_260;
} ParentPayload;

typedef struct GlobalState {
    u8 pad_00[0x38];
    Vec3 position_38;
} GlobalState;

typedef struct SystemState {
    u8 pad_00[0x88];
    u32 flags_88;
} SystemState;

extern GlobalState *player_actor;
extern Task *world_ambience_task;
extern SystemState event_flag_bits;
extern s32 sky_fish_catch_busy;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const char sky_fish_school_message1[];
extern const char sky_fish_school_message2[];
extern const f32 lbl_803491B8;
extern const f32 lbl_803491BC;
extern const f32 lbl_803491C0;
extern const f32 lbl_803491C4;
extern const f32 lbl_803491C8;
extern const f32 lbl_803491CC;
extern const f32 lbl_803491D0;
extern const f32 lbl_803491D4;
extern const f32 lbl_803491D8;
extern const f32 lbl_803491DC;
extern const f64 lbl_803491E0;
extern const f32 lbl_803491E8;
extern const f32 lbl_803491EC;

extern f64 __fabs(f64 value);
extern void world_cell_centre_position(const Vec3i *input, Vec3 *output);
extern void grid_cell_steps(const Vec3 *input, Vec3i *output);
extern void grid_cell_centre(const Vec3 *input, Vec3 *output);
extern void clip_planes_push(void);
extern void clip_planes_pop(void);
extern void view_set_near_far(f32 first, f32 second);
extern void texture_cache_register_list(void *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern void *arena_allocate_list0(s32 size);
extern Task *task_create_payload_after_parent(Task *parent, void *callback, s32 payload_size);
extern void sky_fish_single_task(Task *task);
extern void *field_record_model_textures(void **output, void *controller, s32 index);
extern void *model_chunk_skip_known_header(void *resource);
extern void arena_free_list0(void *allocation);
extern s32 game_rand(void);
extern f64 fn_802629B0(f32 y, f32 x);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(Task *task);

#define MINIMUM(first, second) \
    ((first) < (second) ? (first) : (second))
#define ABSOLUTE_VALUE(value) ((value) < 0.0f ? -(value) : (value))
#define ABSOLUTE_VALUE_FROM(value, zero) \
    ((value) < (zero) ? -(value) : (value))

static inline f32 absolute_float(f32 value)
{
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

static inline void update_heading(ParentPayload *payload)
{
    s32 angle;
    s32 stopped = 0;

    if (payload->acceleration_x_254 == 0.0f &&
        payload->acceleration_z_258 == 0.0f) {
        stopped = 1;
    }
    if (stopped != 0) {
        angle = 0;
    } else {
        angle = (s32)(lbl_803491EC *
                      (f32)fn_802629B0(payload->acceleration_z_258,
                                      payload->acceleration_x_254));
    }
    payload->rotation_044[1] = 0x4000 - angle;
}

#pragma fp_contract on
void sky_fish_school_task(Task *task)
{
    FishOptions *options;
    Vec3 *temporary_slot;
    ParentPayload *payload = (ParentPayload *)task->payload_24;
    Vec3i coords;
    Vec3 map_point;

    options = payload->controller_1C8->options_10;

    coords.x = payload->map_x_16A;
    coords.y = 0;
    coords.z = payload->map_z_16B;
    world_cell_centre_position(&coords, &map_point);

    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position_38, &coords);
    } else {
        return;
    }

    if (payload->gate_260->value_00 != 0) {
        task->state_19 = 0xFF;
    } else if (player_actor == 0) {
        return;
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_803491B8;
    view_set_near_far(view_near, lbl_803491B8);

    switch (task->state_19) {
    case 0: {
        payload->resources_active_1EC = 1;
        if (payload->resource_100 != 0) {
            texture_cache_register_list(payload->resource_100);
            if (payload->controller_1C8->completion_20 != 0) {
                texture_cache_register_list(payload->controller_1C8->completion_20);
            }
        }
        payload->position_038.x -= map_point.x;
        payload->position_038.z -= map_point.z;
        payload->saved_position_104.x = payload->position_038.x;
        payload->saved_position_104.y = payload->position_038.y;
        payload->saved_position_104.z = payload->position_038.z;
        payload->selected_animation_0EC =
            payload->controller_1C8->animation_list_1C->count_00 > 1
                ? payload->controller_1C8->animation_list_1C->item_08
                : 0;
        sky_fish_catch_busy = 0;
        if (payload->controller_1C8->options_10->option_count_00 < 13) {
            debug_print_compiled_out(sky_fish_school_message1);
        }
        payload->time_offset_20C = -30;
        task->state_19 = 1;
        break;
    }

    case 1: {
        s32 child_index;
        Vec3 *temporary;
        s32 attempt;
        s32 first_normal_child;

        if (world_ambience_task == 0) {
            break;
        }

        temporary = (Vec3 *)arena_allocate_list0(options->child_count_04 * 12);

        if (options->special_enabled_24 > 0) {
            Task *child_task;

            first_normal_child = 1;
            child_task = task_create_payload_after_parent(
                world_ambience_task, (void *)sky_fish_single_task, 0x88);
            if (child_task != 0) {
                f32 offset;

                child_task->payload_24 = (ChildPayload *)((u8 *)child_task + 0x40);
                child_task->payload_24->owner_00 = task;
                child_task->payload_24->position_14 = &payload->position_038;
                child_task->payload_24->rotation_source_34 = payload->rotation_044;
                child_task->payload_24->progress_step_54 = lbl_803491BC;
                offset = lbl_803491C0 * (f32)options->random_xz_extent_1C;
                child_task->payload_24->offset_18.x = offset;
                temporary[0].x = offset;
                offset = lbl_803491C0 * (f32)options->random_y_extent_18;
                child_task->payload_24->offset_18.y = offset;
                temporary[0].y = offset;
                offset = lbl_803491C0 * (f32)options->random_xz_extent_1C;
                child_task->payload_24->offset_18.z = offset;
                temporary[0].z = offset;
                child_task->payload_24->scale_44.x = lbl_803491BC;
                child_task->payload_24->scale_44.y = lbl_803491BC;
                child_task->payload_24->scale_44.z = lbl_803491BC;
                child_task->payload_24->render_object_04 = model_chunk_skip_known_header(
                    field_record_model_textures(
                        &child_task->payload_24->resource_08,
                        payload->controller_1C8,
                        1));
                if (child_task->payload_24->render_object_04 == 0) {
                    debug_print_compiled_out(sky_fish_school_message2);
                }
                child_task->payload_24->resource_08 = payload->resource_100;
                child_task->payload_24->model_0C =
                    payload->controller_1C8->animation_list_1C->count_00 > 2
                        ? payload->controller_1C8->animation_list_1C->item_0C
                        : 0;
                child_task->payload_24->animation_10 =
                    payload->controller_1C8->animation_list_1C->count_00 > 3
                        ? payload->controller_1C8->animation_list_1C->item_10
                        : 0;
                child_task->payload_24->motion_bound_30 =
                    (f32)options->motion_bound_14;
                child_task->payload_24->completion_handle_60 =
                    payload->controller_1C8->completion_20->branches_00->special_14
                        ->final_0C->handle_00;
                child_task->payload_24->proximity_58 =
                    (f32)options->proximity_08;
                child_task->payload_24->field_64 = options->special_enabled_24;
                child_task->payload_24->field_70 = options->special_field_70_20;
                child_task->payload_24->time_offset_80 = &payload->time_offset_20C;
                child_task->payload_24->motion_mode_74 = 1;
                child_task->payload_24->signal_84 = &payload->child_signal_210;
                child_task->payload_24->trigger_frame_6C =
                    options->special_trigger_frame_28;
                child_task->payload_24->record_id_78 =
                    options->special_record_id_34;
            }
        } else {
            first_normal_child = 0;
        }

        temporary_slot = &temporary[first_normal_child];
        for (child_index = first_normal_child;
             child_index < options->child_count_04;
             ++temporary_slot, ++child_index) {
            Task *child_task = task_create_payload_after_parent(
                world_ambience_task, (void *)sky_fish_single_task, 0x88);

            if (child_task != 0) {
                f32 minimum_separation;
                f32 zero;

                child_task->payload_24 = (ChildPayload *)((u8 *)child_task + 0x40);
                child_task->payload_24->owner_00 = task;
                child_task->payload_24->position_14 = &payload->position_038;
                child_task->payload_24->rotation_source_34 = payload->rotation_044;
                child_task->payload_24->progress_step_54 = lbl_803491BC;
                zero = lbl_803491C8;
                minimum_separation = lbl_803491CC;

                for (attempt = 0; attempt < 3; ++attempt) {
                    f32 offset;
                    s32 previous;
                    s32 valid;
                    Vec3 *same;

                    offset =
                        lbl_803491C4 * (f32)game_rand() *
                        (f32)options->random_xz_extent_1C;
                    child_task->payload_24->offset_18.x = offset;
                    temporary_slot->x = offset;
                    offset =
                        lbl_803491C4 * (f32)game_rand() *
                        (f32)options->random_y_extent_18;
                    child_task->payload_24->offset_18.y = offset;
                    temporary_slot->y = offset;
                    offset =
                        lbl_803491C4 * (f32)game_rand() *
                        (f32)options->random_xz_extent_1C;
                    valid = 1;
                    child_task->payload_24->offset_18.z = offset;
                    temporary_slot->z = offset;

                    same = temporary_slot;
                    for (previous = 0; previous < child_index; ++previous) {
                        f32 x_distance =
                            ABSOLUTE_VALUE_FROM(
                                same->x - child_task->payload_24->offset_18.x,
                                zero);
                        f32 y_distance =
                            ABSOLUTE_VALUE_FROM(
                                same->y - child_task->payload_24->offset_18.y,
                                zero);
                        f32 z_distance =
                            ABSOLUTE_VALUE_FROM(
                                same->z - child_task->payload_24->offset_18.z,
                                zero);
                        f32 nearest = MINIMUM(
                            MINIMUM(x_distance, y_distance), z_distance);

                        if (nearest < minimum_separation) {
                            valid = 0;
                            break;
                        }
                    }
                    if (valid != 0) {
                        break;
                    }
                }

                child_task->payload_24->scale_44.x = lbl_803491BC;
                child_task->payload_24->scale_44.y = lbl_803491BC;
                child_task->payload_24->scale_44.z = lbl_803491BC;
                child_task->payload_24->render_object_04 =
                    model_chunk_skip_known_header(payload->render_source_0E4);
                child_task->payload_24->resource_08 = payload->resource_100;
                child_task->payload_24->model_0C =
                    payload->controller_1C8->animation_list_1C->count_00 > 0
                        ? payload->controller_1C8->animation_list_1C->item_04
                        : 0;
                child_task->payload_24->animation_10 =
                    payload->selected_animation_0EC;
                child_task->payload_24->motion_bound_30 =
                    (f32)options->motion_bound_14;
                child_task->payload_24->completion_handle_60 =
                    payload->controller_1C8->completion_20->branches_00->normal_08
                        ->final_0C->handle_00;
                child_task->payload_24->proximity_58 =
                    (f32)options->proximity_08;
                child_task->payload_24->field_64 = options->normal_field_64_10;
                child_task->payload_24->field_70 = options->normal_motion_mode_0C;
                child_task->payload_24->time_offset_80 = &payload->time_offset_20C;
                child_task->payload_24->motion_mode_74 = 1;
                if (first_normal_child != 0) {
                    child_task->payload_24->signal_84 = &payload->child_signal_210;
                    child_task->payload_24->trigger_frame_6C =
                        options->special_trigger_frame_28;
                }
                child_task->payload_24->record_id_78 = options->normal_record_id_30;
            }
        }

        arena_free_list0(temporary);
        task->state_19++;
    }

    case 2: {
        grid_cell_centre(&player_actor->position_38, &map_point);
        payload->position_038.x =
            payload->saved_position_104.x + map_point.x -
            lbl_803491D0 * (f32)coords.x;
        payload->position_038.y = payload->saved_position_104.y;
        payload->position_038.z =
            payload->saved_position_104.z + map_point.z -
            lbl_803491D0 * (f32)coords.z;

        {
            f32 distance_x;
            f32 distance_z;
            f32 wrapped;

            distance_x = absolute_float(
                player_actor->position_38.x - payload->position_038.x);
            distance_z = absolute_float(
                player_actor->position_38.z - payload->position_038.z);
            wrapped = lbl_803491D4 - distance_x;
            distance_x = distance_x < wrapped ? distance_x : wrapped;
            wrapped = lbl_803491D8 - distance_z;
            distance_z = distance_z < wrapped ? distance_z : wrapped;

            if (distance_x > lbl_803491DC || distance_z > lbl_803491DC) {
                if (payload->time_offset_20C > -30) {
                    payload->time_offset_20C--;
                }
            } else if (payload->time_offset_20C < 0) {
                payload->time_offset_20C++;
            }
        }

        if ((event_flag_bits.flags_88 & 0x8000) != 0) {
            payload->position_038.x += payload->velocity_x_24C;
            payload->position_038.z += payload->velocity_z_250;
            break;
        }

        {
            f32 magnitude;

            if (payload->acceleration_x_254 < 0.0f) {
                magnitude = -payload->acceleration_x_254;
            } else {
                magnitude = payload->acceleration_x_254;
            }
            if (magnitude < lbl_803491E0 ||
                ABSOLUTE_VALUE(payload->velocity_x_24C +
                               payload->acceleration_x_254) >
                    (f32)options->motion_bound_14) {
                payload->acceleration_x_254 =
                    lbl_803491E8 *
                    (f32)options->acceleration_randomizer_2C *
                    (lbl_803491C4 * (f32)game_rand() -
                     lbl_803491C0);
            } else {
                payload->velocity_x_24C += payload->acceleration_x_254;
                update_heading(payload);
            }
        }

        {
            f32 magnitude;

            if (payload->acceleration_z_258 < 0.0f) {
                magnitude = -payload->acceleration_z_258;
            } else {
                magnitude = payload->acceleration_z_258;
            }
            if (magnitude < lbl_803491E0 ||
                ABSOLUTE_VALUE(payload->velocity_z_250 +
                               payload->acceleration_z_258) >
                    (f32)options->motion_bound_14) {
                payload->acceleration_z_258 =
                    lbl_803491E8 *
                    (f32)options->acceleration_randomizer_2C *
                    (lbl_803491C4 * (f32)game_rand() -
                     lbl_803491C0);
            } else {
                payload->velocity_z_250 += payload->acceleration_z_258;
                update_heading(payload);
            }
        }

        payload->position_038.x += payload->velocity_x_24C;
        payload->position_038.z += payload->velocity_z_250;
        break;
    }

    case 0xFF:
        if (payload->resources_active_1EC != 0 && payload->resource_100 != 0) {
            texture_cache_release_list(payload->resource_100, 0);
            if (payload->controller_1C8->completion_20 != 0) {
                texture_cache_release_list(payload->controller_1C8->completion_20, 0);
            }
        }
        route_task_release(task);
        break;
    }

    clip_planes_pop();
}
#pragma fp_contract reset
