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

typedef struct GlobalState {
    u8 pad_00[0x38];
    Vec3 position_38;
} GlobalState;

extern GlobalState *player_actor;
extern Task *world_ambience_task;
extern s32 sky_fish_catch_busy;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const char sky_fish_school_message1[];
extern const f32 lbl_803491B8;
extern const f32 lbl_803491BC;
extern const f32 lbl_803491C4;
extern const f32 lbl_803491C8;
extern const f32 lbl_803491D0;
extern const f32 lbl_803491D4;
extern const f32 lbl_803491D8;
extern const f32 lbl_803491DC;
extern const f32 lbl_803491E8;

extern void world_cell_centre_position(const Vec3i *input, Vec3 *output);
extern void grid_cell_steps(const Vec3 *input, Vec3i *output);
extern void grid_cell_centre(const Vec3 *input, Vec3 *output);
extern void clip_planes_push(void);
extern void clip_planes_pop(void);
extern void view_set_near_far(f32 first, f32 second);
extern void texture_cache_register_list(void *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern Task *task_create_payload_after_parent(Task *parent, void *callback, s32 payload_size);
extern void sky_fish_single_task(Task *task);
extern void *model_chunk_skip_known_header(void *resource);
extern s32 game_rand(void);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(Task *task);

static inline f32 absolute_float(f32 value)
{
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

typedef struct ParentPayload9E40 {
    u8 pad_000[0x08];
    s32 field_008;
    f32 field_00C;
    f32 field_010;
    u8 pad_014[0x18];
    s32 field_02C;
    u8 pad_030[0x08];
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
    u8 pad_210[0x50];
    Gate *gate_260;
} ParentPayload9E40;

extern const f32 lbl_803491F8;

#pragma fp_contract on
void sky_fish_shoal_task(Task *task)
{
    FishOptions *options;
    ParentPayload9E40 *payload = (ParentPayload9E40 *)task->payload_24;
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
    case 0:
        payload->resources_active_1EC = 1;
        if (payload->resource_100 != 0) {
            texture_cache_register_list(payload->resource_100);
            if (payload->controller_1C8->completion_20 != 0) {
                texture_cache_register_list(payload->controller_1C8->completion_20);
            }
        }
        payload->field_00C = lbl_803491F8;
        payload->field_010 = lbl_803491B8;
        payload->field_008 = 1;
        payload->field_02C = 1;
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

    case 1: {
        s32 child_index;

        if (world_ambience_task == 0) {
            break;
        }

        for (child_index = 0; child_index < options->child_count_04;
             ++child_index) {
            Task *child_task = task_create_payload_after_parent(
                world_ambience_task, (void *)sky_fish_single_task, 0x88);

            if (child_task != 0) {
                f32 offset;

                child_task->payload_24 = (ChildPayload *)((u8 *)child_task + 0x40);
                child_task->payload_24->owner_00 = task;
                child_task->payload_24->position_14 = &payload->position_038;
                child_task->payload_24->progress_step_54 = lbl_803491BC;

                offset = lbl_803491C4 * (f32)game_rand() *
                         (f32)options->random_xz_extent_1C;
                child_task->payload_24->offset_18.x = offset;
                offset = lbl_803491C4 * (f32)game_rand() *
                         (f32)options->random_y_extent_18;
                child_task->payload_24->offset_18.y = offset;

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
                child_task->payload_24->motion_mode_74 = 0;
                child_task->payload_24->random_amplitude_5C =
                    lbl_803491E8 * (f32)options->acceleration_randomizer_2C;
                child_task->payload_24->record_id_78 = options->normal_record_id_30;
            }
        }
        task->state_19++;
    }

    case 2: {
        f32 distance_x;
        f32 distance_z;
        f32 wrapped;

        grid_cell_centre(&player_actor->position_38, &map_point);
        payload->position_038.x =
            payload->saved_position_104.x + map_point.x -
            lbl_803491D0 * (f32)coords.x;
        payload->position_038.y = payload->saved_position_104.y;
        payload->position_038.z =
            payload->saved_position_104.z + map_point.z -
            lbl_803491D0 * (f32)coords.z;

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
