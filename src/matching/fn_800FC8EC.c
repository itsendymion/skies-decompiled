typedef signed int s32;
typedef signed char s8;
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

typedef struct RouteEntry {
    u32 word_00;
    u32 relative_04;
    u32 bit_selector_08;
    u32 byte_index_0C;
} RouteEntry;

typedef struct Auxiliary {
    s32 count_00;
    u8 pad_04[4];
    s32 value_08;
} Auxiliary;

typedef struct Owner {
    u8 pad_00[0x10];
    RouteTable *table_10;
    u8 pad_14[8];
    Auxiliary *auxiliary_1C;
    u8 pad_20[0x34];
    f32 field_54;
} Owner;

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
    u8 pad_104[0xB8];
    void *handle_1BC;
    u8 pad_1C0[8];
    Owner *owner_1C8;
    u8 pad_1CC[0x20];
    u8 saved_blob_1EC[0x24];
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
} State;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    State *payload_24;
} Task;

extern State *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_80349A70;
extern const f32 lbl_80349A74;
extern const f32 lbl_80349A78;
extern const f32 lbl_80349A94;
extern const f32 lbl_80349A98;
extern const f32 lbl_80349A8C;
extern const f64 lbl_80349AA0;
extern const f32 lbl_80349AA8;
extern const f32 lbl_80349AAC;
extern const f32 lbl_80349AB0;
extern const f32 lbl_80349AB4;
extern const f32 lbl_80349AD4;
extern const f32 lbl_80349AD8;
extern const f32 lbl_80349ADC;

extern u32 event_flag_bits[];
extern s8 script_byte_variables[];
extern u32 route_ship_contact_active;

extern void clip_planes_push(void);
extern void view_set_near_far(f32 first, f32 second);
extern void texture_cache_register_list(void *resource);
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
extern s32 route_counter_advance_in_group(State *state);
extern void manship_record_store_or_release(u16 id, void *snapshot);
extern void actor_script_state_free(State *state);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void route_task_release(Task *task);
extern s32 actor_poll_sync_record(State *state);
extern void *memcpy(void *destination, const void *source, u32 size);

extern const char six_state_ship_route_message[];
extern const char restarting_ship_route_message[];

#define MAX_VALUE(first, second) ((first) > (second) ? (first) : (second))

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
            other = lbl_80349A74 - delta.x;                                  \
            delta.x = delta.x < other ? delta.x : other;                     \
            other = lbl_80349A78 - delta.z;                                  \
            delta.z = delta.z < other ? delta.z : other;                     \
            if (delta.x > lbl_80349AA8 || delta.z > lbl_80349AA8) {           \
                (blocked) = 1;                                                \
            } else {                                                          \
                sound_category_nearest_distance(category,                                         \
                    MAX_VALUE(delta.x, MAX_VALUE(delta.y, delta.z)));         \
                (blocked) = 0;                                                \
            }                                                                 \
        }                                                                     \
    } while (0)

#pragma fp_contract on
void restarting_ship_route_task(Task *task)
{
    State *state = task->payload_24;
    u32 table_index = state->table_index_218;
    u32 *table_words = (u32 *)state->owner_1C8->table_10;
    u32 entry_index = (table_words + table_index)[1];
    RouteEntry *entry;
    u32 bit_selector;
    u32 byte_index;

    entry_index += table_index;
    entry = (RouteEntry *)(table_words + entry_index);
    bit_selector = entry->bit_selector_08;
    byte_index = entry->byte_index_0C;

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_80349A94;
    view_set_near_far(view_near, lbl_80349A94);

    switch (task->state_19) {
    case 0: {
        u32 *cursor;
        u32 *words;
        u32 cursor_value;
        u32 table_word;
        u32 upper_bound;

        texture_cache_register_list(state->resource_100);
        state->scalars_00C[0] = lbl_80349A98;
        state->scalars_00C[1] = lbl_80349A94;
        state->enabled_008 = 1;
        state->field_02C = 1;
        actor_script_state_create(task);

        state->field_0EC =
            state->owner_1C8->auxiliary_1C->count_00 > 1
                ? state->owner_1C8->auxiliary_1C->value_08
                : 0;

        state->snapshot_25C = manship_record_load(state, 0x70);
        if (manship_record_was_new() != 0) {
            state->waypoint_210 = 1;
            state->table_index_218 =
                state->owner_1C8->table_10->base_38 * 3 + 14;
            words = (u32 *)state->owner_1C8->table_10;
            cursor = words + state->table_index_218;
            table_word = words[0];
            cursor++;
            cursor_value = cursor[0];
            upper_bound = state->table_index_218 + cursor_value + 3;
            if (table_word < upper_bound) {
                debug_print_compiled_out(restarting_ship_route_message);
            }
            task->state_19 = 4;
            state->saved_state_21C = 4;
            if (state->handle_1BC != 0) {
                collision_list_update_world(state->handle_1BC);
            }
            state->velocity_24C.x = (f32)(lbl_80349AA0 *
                (f64)angle_cosine_16bit(state->angles_044[1] - 0x4000));
            state->velocity_24C.z = (f32)(lbl_80349AA0 *
                (f64)-angle_sine_16bit(state->angles_044[1] - 0x4000));
            field_ship_aim_at_waypoint(state);
            route_object_draw_with_textures(state);
            clip_planes_pop();
            goto done;
        } else {
            memcpy(state->saved_blob_1EC, state->snapshot_25C, 0x70);
            memcpy(&state->position_038, &state->saved_position_23C, 0x0C);
            memcpy(state->angles_044, state->saved_angles_22C, 0x0C);
            task->state_19 = state->saved_state_21C;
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
        threshold = lbl_80349AAC * (f32)table->scale_28;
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
                acceleration = lbl_80349AAC;
                state->velocity_24C.x += acceleration * direction.x;
                state->velocity_24C.y += acceleration * direction.y;
                state->velocity_24C.z += acceleration * direction.z;
            }
            field_ship_steer_waypoints(state);
        } else {
            state->velocity_24C.x = (f32)(lbl_80349AA0 *
                (f64)angle_cosine_16bit(state->angles_044[1] - 0x4000));
            state->velocity_24C.z = (f32)(lbl_80349AA0 *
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
        field_ship_steer_waypoints(state);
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
        if (distance > lbl_80349AD4) {
            speed = vector_normalise(&direction);
            threshold = lbl_80349AD8 * speed;
            if (threshold > distance) {
                f32 scale = distance / threshold;
                state->velocity_24C.x *= scale;
                state->velocity_24C.y *= scale;
                state->velocity_24C.z *= scale;
            }
        } else {
            route_counter_advance_in_group(state);
            route_counter_advance_in_group(state);
            event_flag_bits[bit_selector >> 5] |=
                1U << (bit_selector & 31);
            script_byte_variables[byte_index] = 0;
            state->field_258 = lbl_80349A70;
            route_ship_contact_active = 0;
            task->state_19 = 4;
            state->saved_state_21C = 4;
        }
        field_ship_steer_waypoints(state);
        if (state->handle_1BC != 0) {
            collision_list_update_world(state->handle_1BC);
        }
        route_object_draw_with_textures(state);
        goto common;
    }

    case 4: {
        s32 blocked;
        s32 status;

        if (script_actor_step(state) != 0) {
            goto common;
        }
        UPDATE_PROXIMITY(state, blocked);
        if (blocked != 0) {
            goto common;
        }
        status = actor_poll_sync_record(state);
        switch (status) {
        case 2: {
            RouteTable *table = task->payload_24->owner_1C8->table_10;

            state->position_038.x = (f32)table->points_3C[0];
            state->position_038.y = (f32)table->points_3C[1];
            state->position_038.z = (f32)table->points_3C[2];
            state->angles_044[1] =
                (s32)(lbl_80349ADC * state->owner_1C8->field_54);
            state->velocity_24C.x = (f32)(lbl_80349AA0 *
                (f64)angle_cosine_16bit(state->angles_044[1] - 0x4000));
            state->velocity_24C.z = (f32)(lbl_80349AA0 *
                (f64)-angle_sine_16bit(state->angles_044[1] - 0x4000));
            field_ship_aim_at_waypoint(state);
            break;
        }
        case 1:
            task->state_19 = 1;
            break;
        default:
            if (script_byte_variables[byte_index] < 200) {
                state->field_258 += lbl_80349A8C;
                route_ship_contact_active = route_ship_contact_active + 1;
            }
            if (route_ship_contact_active > 30U) {
                route_ship_contact_active = 0;
                script_byte_variables[byte_index]++;
            }
            break;
        }
        if (state->handle_1BC != 0) {
            collision_list_update_world(state->handle_1BC);
        }
        route_object_draw_with_textures(state);
        goto common;
    }

    case 0xFF:
        memcpy(state->saved_angles_22C, state->angles_044, 0x0C);
        memcpy(&state->saved_position_23C, &state->position_038, 0x0C);
        memcpy(state->snapshot_25C, state->saved_blob_1EC, 0x70);
        manship_record_store_or_release(*(u16 *)((u8 *)state + 0x17A), state->snapshot_25C);
        actor_script_state_free(state);
        texture_cache_release_list(state->resource_100, 0);
        route_task_release(task);
        break;
    }

common:
    if (task->state_19 != 0xFF && actor_poll_sync_record(state) == 2) {
        task->state_19 = 0xFF;
    }
    clip_planes_pop();

done:
    return;
}
#pragma fp_contract reset
