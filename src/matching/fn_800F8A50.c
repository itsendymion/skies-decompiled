typedef signed int s32;
typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct PathData {
    s32 word_00;
    u8 pad_04[0x0C];
    s32 type_10;
    u8 pad_14[0x14];
    u32 scale_28;
    u8 pad_2C[0x0C];
    u32 base_38;
    s32 points_3C[1];
} PathData;

typedef struct RouteTable {
    s32 word_00;
    u8 pad_04[0x0C];
    PathData *path_10;
    u8 pad_14[0x10];
    s32 mode_24;
    u32 scale_28;
    u8 pad_2C[0x0C];
    u32 base_38;
    s32 points_3C[1];
} RouteTable;

typedef struct Auxiliary {
    s32 count_00;
    u8 pad_04[4];
    s32 value_08;
} Auxiliary;

typedef struct OwnerLink3 {
    s32 value_00;
} OwnerLink3;

typedef struct OwnerLink2 {
    u8 pad_00[0x0C];
    OwnerLink3 *link_0C;
} OwnerLink2;

typedef struct OwnerLink1 {
    u8 pad_00[8];
    OwnerLink2 *link_08;
} OwnerLink1;

typedef struct OwnerRoot {
    OwnerLink1 *link_00;
} OwnerRoot;

typedef struct Owner {
    u8 pad_00[4];
    void *resource_04;
    u8 pad_08[8];
    RouteTable *table_10;
    u8 pad_14[8];
    Auxiliary *auxiliary_1C;
    OwnerRoot *root_20;
} Owner;

typedef struct RouteGuard {
    s32 word_00;
} RouteGuard;

typedef struct State {
    u8 pad_000[8];
    s32 enabled_008;
    f32 scalars_00C[2];
    u8 pad_014[0x18];
    s32 field_02C;
    u8 pad_030[8];
    Vec3 position_038;
    s32 angles_044[3];
    u8 pad_050[0x9C];
    s32 field_0EC;
    u8 pad_0F0[0x10];
    void *resource_100;
    u8 pad_104[0x76];
    u16 id_17A;
    u8 pad_17C[0x40];
    void *handle_1BC;
    u8 pad_1C0[8];
    Owner *owner_1C8;
    u8 pad_1CC[0x20];
    u8 saved_blob_1EC[0x14];
    s16 counter_200;
    s16 counter_202;
    u8 pad_204[0x0C];
    s32 waypoint_210;
    s32 direction_214;
    s32 table_index_218;
    u8 saved_state_21C;
    u8 pad_21D[0x0F];
    s32 saved_angles_22C[3];
    u8 pad_238[4];
    Vec3 saved_position_23C;
    u8 pad_248[4];
    Vec3 velocity_24C;
    f32 field_258;
    void *snapshot_25C;
    RouteGuard *route_guard_260;
} State;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    State *payload_24;
} Task;

extern State *player_actor;
extern s32 player_ship_placed;
extern s32 player_input_diverted;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;

extern u32 event_flag_bits[];
extern void (*field_ship_steer)(State *state);
extern u32 route_ship_contact_active;
extern s32 pursuer_ship_marker_texture;
extern s32 pursuer_ship_marker_angle;

extern void clip_planes_push(void);
extern void view_set_near_far(f32 first, f32 second);
extern void texture_cache_register_list(void *resource);
extern void collision_list_unlink(void *resource);
extern void actor_script_state_create(Task *task);
extern void *manship_record_load(State *state, s32 size);
extern s32 manship_record_was_new(void);
extern void collision_list_update_world(void *handle);
extern void route_object_draw_with_textures(State *state);
extern void clip_planes_pop(void);
extern void debug_print_compiled_out(const char *format, ...);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern void field_ship_aim_at_waypoint(State *state);
extern void sound_category_nearest_distance(s32 type, f32 distance);
extern s32 script_actor_step(State *state);
extern f32 math_signed_sqrt(f32 value);
extern f32 vector_normalise(Vec3 *vector);
extern void field_ship_steer_waypoints(State *state);
extern void pursuer_steer_toward_ship(State *state);
extern s32 route_counter_advance_in_group(State *state);
extern void manship_record_store_or_release(u16 id, void *snapshot);
extern void actor_script_state_free(State *state);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(Task *task);
extern s32 actor_poll_sync_record(State *state);
extern s32 script_entry_test_number(void *resource);
extern void script_entry_select_number(void *resource);
extern void sound_effect_play(s32 first, s32 second, s32 third);
extern f64 fn_802629B0(f32 first, f32 second);
extern void *memcpy(void *destination, const void *source, u32 size);

extern const char field_ship_route_saved_message1[];
extern const char field_ship_route_saved_message2[];

#define MAX_VALUE(first, second) ((first) > (second) ? (first) : (second))
#define ABS_VALUE(value) ((value) < 0.0f ? -(value) : (value))

#define UPDATE_PROXIMITY(state, blocked)                                      \
    do {                                                                      \
        s32 category = (s32)(state)->owner_1C8->table_10->path_10;           \
        State *target = player_actor;                                         \
        if (target == 0) {                                                    \
            (blocked) = 1;                                                    \
        } else {                                                              \
            Vec3 delta;                                                       \
            f32 other;                                                        \
            delta.x = (state)->position_038.x - target->position_038.x;       \
            if (delta.x < 0.0f) delta.x = -delta.x;                          \
            delta.y = (state)->position_038.y - target->position_038.y;       \
            if (delta.y < 0.0f) delta.y = -delta.y;                          \
            delta.z = (state)->position_038.z - target->position_038.z;       \
            if (delta.z < 0.0f) delta.z = -delta.z;                          \
            other = 16800.0f - delta.x;                                  \
            delta.x = delta.x < other ? delta.x : other;                     \
            other = 14400.0f - delta.z;                                  \
            delta.z = delta.z < other ? delta.z : other;                     \
            if (delta.x > 1200.0f || delta.z > 1200.0f) {           \
                (blocked) = 1;                                                \
            } else {                                                          \
                sound_category_nearest_distance(category,                                         \
                    MAX_VALUE(delta.x, MAX_VALUE(delta.y, delta.z)));         \
                (blocked) = 0;                                                \
            }                                                                 \
        }                                                                     \
    } while (0)

#pragma fp_contract on
static inline void route_check_leave(Task *task, State *state, State *target, u32 *words)
{
    u32 end = words[0];
    Vec3 delta;
    f32 other;

    delta.x = (f32)(s32)words[end - 2];
    delta.z = (f32)(s32)words[end];
    delta.x = target->position_038.x - delta.x;
    if (delta.x < 0.0f) {
        delta.x = -delta.x;
    }
    delta.z = target->position_038.z - delta.z;
    if (delta.z < 0.0f) {
        delta.z = -delta.z;
    }
    other = 16800.0f - delta.x;
    delta.x = delta.x < other ? delta.x : other;
    other = 14400.0f - delta.z;
    delta.z = delta.z < other ? delta.z : other;
    if (delta.x > 1500.0f || delta.z > 1500.0f) {
        state->field_258 = 0.0f;
        route_ship_contact_active = 0;
        task->state_19 = state->saved_state_21C;
    }
}

static inline u32 *route_words(State *state)
{
    return (u32 *)state->owner_1C8->table_10;
}

void field_ship_route_saved_task(Task *task)
{
    State *state = task->payload_24;
    f32 distance;
    f32 target_delta_x;
    f32 target_delta_z;

    {
        u32 *words = route_words(state);
        u32 end_index = words[0];
        u32 route_word = words[end_index - 5];
        u32 route_used = event_flag_bits[route_word >> 5] &
            (1U << (route_word & 31));

        route_used = !!route_used;
        if (route_used != 0) {
            if (state->handle_1BC != 0) {
                collision_list_unlink(state->handle_1BC);
            }
            task->state_19 = 6;
        }
    }
    if (state->route_guard_260->word_00 != 0) {
        task->state_19 = 0xFF;
    } else {
        State *target;

        if ((target = player_actor) == 0) {
            return;
        }
        if (task->state_19 != 0xFF && player_ship_placed == 0) {
            return;
        }
        if (task->state_19 > 1 && task->state_19 < 5 &&
            (event_flag_bits[34] & 0x8000) == 0) {
            u32 *words = route_words(state);
            u32 end_index = words[0];
            Vec3 route_delta;
            f32 route_height;
            f32 other;

            route_delta.x = (f32)(s32)words[end_index - 2];
            route_height = (f32)(s32)words[end_index - 1];
            route_delta.z = (f32)(s32)words[end_index];
            route_delta.x = target->position_038.x - route_delta.x;
            if (route_delta.x < 0.0f) {
                route_delta.x = -route_delta.x;
            }
            route_delta.z = target->position_038.z - route_delta.z;
            if (route_delta.z < 0.0f) {
                route_delta.z = -route_delta.z;
            }
            other = 16800.0f - route_delta.x;
            route_delta.x = route_delta.x < other ? route_delta.x : other;
            other = 14400.0f - route_delta.z;
            route_delta.z = route_delta.z < other ? route_delta.z : other;
            route_delta.y = target->position_038.y - route_height;
            if (route_delta.y < 0.0f) {
                route_delta.y = -route_delta.y;
            }
            route_delta.x = MAX_VALUE(route_delta.x,
                MAX_VALUE(route_delta.y, route_delta.z));

            if (route_delta.x < (f32)words[end_index - 4]) {
                field_ship_steer = pursuer_steer_toward_ship;

                target_delta_x = target->position_038.x -
                    state->position_038.x;
                if (target_delta_x < -8400.0f) {
                    target_delta_x += 16800.0f;
                } else if (target_delta_x > 8400.0f) {
                    target_delta_x -= 16800.0f;
                }
                target_delta_z = target->position_038.z -
                    state->position_038.z;
                if (target_delta_z < -7200.0f) {
                    target_delta_z += 14400.0f;
                } else if (target_delta_z > 7200.0f) {
                    target_delta_z -= 14400.0f;
                }
                distance = ABS_VALUE(target->position_038.y - state->position_038.y);

                distance = MAX_VALUE(ABS_VALUE(target_delta_x),
                    MAX_VALUE(ABS_VALUE(distance),
                        ABS_VALUE(target_delta_z)));

                {
                    u32 *current_words = route_words(state);
                    if (distance < (f32)current_words[current_words[0] - 3] &&
                        player_input_diverted == 0) {
                        player_input_diverted = 1;
                        if (script_entry_test_number(state->owner_1C8->resource_04) != 0) {
                            state->field_258 = 1.0f;
                            route_ship_contact_active = 1;
                            script_entry_select_number(state->owner_1C8->resource_04);
                        } else {
                            debug_print_compiled_out(field_ship_route_saved_message1);
                        }
                    }
                }

                if (state->counter_200 == 0) {
                    sound_effect_play(8, 5, 14);
                }
                state->counter_200++;
                if ((f32)(state->counter_200 * 7) > distance) {
                    state->counter_200 = 0;
                }

                state->counter_202++;
                switch (state->counter_202) {
                case 1:
                case 2: {
                    s32 angle;
                    s32 stationary = 0;
                    if (0.0f == target_delta_z && 0.0f == target_delta_x) {
                        stationary = 1;
                    }
                    if (stationary != 0) {
                        angle = 0;
                    } else {
                        angle = (s32)(10430.378f *
                            (f32)fn_802629B0(target_delta_x, target_delta_z));
                    }
                    angle = player_actor->angles_044[1] - angle + 0x4000;
                    if (task->state_19 != 0) {
                        pursuer_ship_marker_texture = state->owner_1C8->root_20->link_00
                            ->link_08->link_0C->value_00;
                        pursuer_ship_marker_angle = angle;
                    }
                    break;
                }
                case 4:
                    state->counter_202 = 0;
                    break;
                default:
                    break;
                }
            } else {
                field_ship_steer = field_ship_steer_waypoints;
            }
        } else {
            field_ship_steer = field_ship_steer_waypoints;
        }
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = -1200.0f;
    view_set_near_far(view_near, -1200.0f);

    switch (task->state_19) {
    case 0: {
        RouteTable *table;
        u32 *cursor;
        u32 *words;
        u32 cursor_value;
        u32 table_word;
        u32 upper_bound;

        state->saved_blob_1EC[0] = 1;
        if (state->resource_100 != 0) {
            texture_cache_register_list(state->resource_100);
        }
        if (state->owner_1C8->root_20 != 0) {
            texture_cache_register_list(state->owner_1C8->root_20);
        }
        state->scalars_00C[0] = -1100.0f;
        state->scalars_00C[1] = -1200.0f;
        state->enabled_008 = 1;
        state->field_02C = 1;
        actor_script_state_create(task);

        state->field_0EC =
            state->owner_1C8->auxiliary_1C->count_00 > 1
                ? state->owner_1C8->auxiliary_1C->value_08
                : 0;

        state->snapshot_25C = manship_record_load(state, 0x70);
        if (manship_record_was_new() != 0) {
            table = state->owner_1C8->table_10;
            switch (table->mode_24) {
            case 0:
                task->state_19 = 4;
                state->saved_state_21C = 4;
                if (state->handle_1BC != 0) {
                    collision_list_update_world(state->handle_1BC);
                }
                route_object_draw_with_textures(state);
                clip_planes_pop();
                goto done;
            case 1:
            case 2:
                state->position_038.x = (f32)table->points_3C[0];
                state->position_038.y = (f32)table->points_3C[1];
                state->position_038.z = (f32)table->points_3C[2];
                state->waypoint_210 = 1;
                state->table_index_218 =
                    state->owner_1C8->table_10->base_38 * 3 + 14;
                words = (u32 *)state->owner_1C8->table_10;
                cursor = words + state->table_index_218;
                table_word = words[0];
                cursor++;
                cursor_value = cursor[0];
                upper_bound = state->table_index_218 + cursor_value + 7;
                if (table_word != upper_bound) {
                    debug_print_compiled_out(field_ship_route_saved_message2);
                }
                state->velocity_24C.x = (f32)(0.01 *
                    (f64)angle_cosine_16bit(state->angles_044[1] - 0x4000));
                state->velocity_24C.z = (f32)(0.01 *
                    (f64)-angle_sine_16bit(state->angles_044[1] - 0x4000));
                field_ship_aim_at_waypoint(state);
                task->state_19 = 1;
                state->saved_state_21C = 1;
                break;
            default:
                break;
            }
        } else {
            memcpy(state->saved_blob_1EC, state->snapshot_25C, 0x70);
            memcpy(&state->position_038, &state->saved_position_23C, 0x0C);
            memcpy(state->angles_044, state->saved_angles_22C, 0x0C);
            if (route_ship_contact_active != 0) {
                task->state_19 = 5;
            } else {
                task->state_19 = state->saved_state_21C;
            }
            goto common;
        }
        /* fall through */
    }

    case 1: {
        RouteTable *table;
        Vec3 direction;
        f32 distance;
        f32 speed;
        f32 threshold;
        s32 blocked;
        s32 point_index;
        s32 *points;

        UPDATE_PROXIMITY(state, blocked);
        if (blocked != 0) {
            script_actor_step(state);
            goto common;
        }
        if (script_actor_step(state) != 0) {
            goto common;
        }

        point_index = state->waypoint_210 * 3;
        table = state->owner_1C8->table_10;
        points = table->points_3C;
        threshold = 0.01f * (f32)table->scale_28;
        speed = 0.0f;
        distance = math_signed_sqrt(
            (state->position_038.x - (f32)points[point_index]) *
            (state->position_038.x - (f32)points[point_index]) +
            (state->position_038.y - (f32)points[point_index + 1]) *
            (state->position_038.y - (f32)points[point_index + 1]) +
            (state->position_038.z - (f32)points[point_index + 2]) *
            (state->position_038.z - (f32)points[point_index + 2]));
        memcpy(&direction, &state->velocity_24C, 0x0C);
        if (direction.x != 0.0f || direction.y != 0.0f ||
            direction.z != 0.0f) {
            f32 acceleration;

            speed = vector_normalise(&direction);
            if (speed >= threshold) {
                task->state_19 = 2;
                state->saved_state_21C = 2;
            } else {
                acceleration = 0.01f;
                state->velocity_24C.x += acceleration * direction.x;
                state->velocity_24C.y += acceleration * direction.y;
                state->velocity_24C.z += acceleration * direction.z;
            }
            field_ship_steer(state);
        } else {
            state->velocity_24C.x = (f32)(0.01 *
                (f64)angle_cosine_16bit(state->angles_044[1] - 0x4000));
            state->velocity_24C.z = (f32)(0.01 *
                (f64)-angle_sine_16bit(state->angles_044[1] - 0x4000));
            field_ship_aim_at_waypoint(state);
        }
        if (speed >= distance) {
            if (route_counter_advance_in_group(state) != 0) {
                task->state_19 = 3;
                state->saved_state_21C = 3;
            } else {
                task->state_19 = 2;
                state->saved_state_21C = 2;
            }
        }
        if (state->handle_1BC != 0) {
            collision_list_update_world(state->handle_1BC);
        }
        route_object_draw_with_textures(state);
        goto common;
    }

    case 2: {
        RouteTable *table;
        Vec3 direction;
        f32 distance;
        f32 speed;
        s32 blocked;
        s32 point_index;
        s32 *points;

        UPDATE_PROXIMITY(state, blocked);
        if (blocked != 0) {
            script_actor_step(state);
            goto common;
        }
        if (script_actor_step(state) != 0) {
            goto common;
        }
        point_index = state->waypoint_210 * 3;
        table = state->owner_1C8->table_10;
        points = table->points_3C;
        distance = math_signed_sqrt(
            (state->position_038.x - (f32)points[point_index]) *
            (state->position_038.x - (f32)points[point_index]) +
            (state->position_038.y - (f32)points[point_index + 1]) *
            (state->position_038.y - (f32)points[point_index + 1]) +
            (state->position_038.z - (f32)points[point_index + 2]) *
            (state->position_038.z - (f32)points[point_index + 2]));
        memcpy(&direction, &state->velocity_24C, 0x0C);
        speed = vector_normalise(&direction);
        field_ship_steer(state);
        if (speed >= distance && route_counter_advance_in_group(state) != 0) {
            task->state_19 = 3;
            state->saved_state_21C = 3;
        }
        if (state->handle_1BC != 0) {
            collision_list_update_world(state->handle_1BC);
        }
        route_object_draw_with_textures(state);
        goto common;
    }

    case 3: {
        RouteTable *table;
        Vec3 direction;
        f32 distance;
        f32 speed;
        f32 threshold;
        s32 blocked;
        s32 point_index;
        s32 *points;

        UPDATE_PROXIMITY(state, blocked);
        if (blocked != 0) {
            script_actor_step(state);
            goto common;
        }
        if (script_actor_step(state) != 0) {
            goto common;
        }
        point_index = state->waypoint_210 * 3;
        table = state->owner_1C8->table_10;
        points = table->points_3C;
        distance = math_signed_sqrt(
            (state->position_038.x - (f32)points[point_index]) *
            (state->position_038.x - (f32)points[point_index]) +
            (state->position_038.y - (f32)points[point_index + 1]) *
            (state->position_038.y - (f32)points[point_index + 1]) +
            (state->position_038.z - (f32)points[point_index + 2]) *
            (state->position_038.z - (f32)points[point_index + 2]));
        memcpy(&direction, &state->velocity_24C, 0x0C);
        if (distance > 0.1f) {
            speed = vector_normalise(&direction);
            threshold = 30.0f * speed;
            if (threshold > distance) {
                f32 scale = distance / threshold;
                state->velocity_24C.x *= scale;
                state->velocity_24C.y *= scale;
                state->velocity_24C.z *= scale;
            }
        } else {
            route_counter_advance_in_group(state);
            task->state_19 = 1;
            state->saved_state_21C = 1;
        }
        field_ship_steer(state);
        if (state->handle_1BC != 0) {
            collision_list_update_world(state->handle_1BC);
        }
        route_object_draw_with_textures(state);
        goto common;
    }

    case 4: {
        s32 blocked;

        UPDATE_PROXIMITY(state, blocked);
        if (blocked != 0) {
            script_actor_step(state);
            goto common;
        }
        if (script_actor_step(state) != 0) {
            goto common;
        }
        if (state->handle_1BC != 0) {
            collision_list_update_world(state->handle_1BC);
        }
        route_object_draw_with_textures(state);
        goto common;
    }

    case 5:
        script_actor_step(state);
        route_check_leave(task, state, player_actor, route_words(state));
        goto common;

    case 6:
        break;

    case 0xFF:
        if ((s8)state->saved_blob_1EC[0] != 0) {
            memcpy(state->saved_angles_22C, state->angles_044, 0x0C);
            memcpy(&state->saved_position_23C, &state->position_038, 0x0C);
            memcpy(state->snapshot_25C, state->saved_blob_1EC, 0x70);
            manship_record_store_or_release(state->id_17A, state->snapshot_25C);
            actor_script_state_free(state);
            if (state->resource_100 != 0) {
                texture_cache_release_list(state->resource_100, 0);
            }
            if (state->owner_1C8->root_20 != 0) {
                texture_cache_release_list(state->owner_1C8->root_20, 0);
            }
        }
        route_task_release(task);
        break;
    }

common:
    if (task->state_19 != 0xFF && actor_poll_sync_record(state) == 2) {
        task->state_19 = 6;
    }
    clip_planes_pop();

done:
    return;
}
#pragma fp_contract reset
