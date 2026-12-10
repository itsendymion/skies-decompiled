typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct HitXZ {
    f32 x;
    f32 z;
} HitXZ;
typedef struct CollisionCore {
    Vec3 first;
    Vec3 second;
} CollisionCore;
typedef struct CollisionState {
    CollisionCore segment;
    Vec3 third_point;
    u16 candidate_flags_24;
    u16 pad_26;
    u32 pool_selector_28;
    s16 pool_index_2c;
    s16 resource_index_2e;
    u16 flags_30;
    u16 pad_32;
} CollisionState;
typedef struct MotionState {
    u8 pad_00[0x5c];
    f32 velocity_x_5c;
    u8 pad_60[4];
    f32 velocity_z_64;
} MotionState;
typedef struct Line3 {
    Vec3 start;
    Vec3 delta;
} Line3;
extern Vec3 ship_barrier_normal;
extern f32 ship_barrier_distance;
__declspec(section ".sdata2") extern const f32 lbl_803492FC;
__declspec(section ".sdata2") extern const f32 lbl_80349310;
__declspec(section ".sdata2") extern const f32 lbl_80349324;
__declspec(section ".sdata2") extern const f32 lbl_80349328;
__declspec(section ".sdata2") extern const f32 lbl_8034932C;
__declspec(section ".sdata2") extern const f32 lbl_80349330;
extern s32 collision_push_scan_swapped(Vec3 *, Vec3 *, Vec3 *, CollisionState *);
extern f32 angle_sine_16bit(s32);
extern f32 angle_cosine_16bit(s32);
extern f32 geometry_point_line_distance(Vec3 *, Line3 *, Vec3 *);
extern f32 vector_normalise(Vec3 *);
extern void matrix_transform_point(Vec3 *, const Vec3 *, s32);
extern s32 ground_floor_position(Vec3 *, CollisionState *);
extern s32 collision_push_floor_open(s32, Vec3 *, f32, CollisionState *);
extern f32 ship_barrier_height_offset(Vec3 *, CollisionState *);
extern f32 math_signed_sqrt(double);
s32 ship_steer_off_barrier_near(Vec3 *position, MotionState *motion, CollisionState *source_state) {
    CollisionState state;
    Vec3 hits[3];
    CollisionCore current_core;
    CollisionCore previous_core;
    Vec3 initial_hits[2];
    CollisionCore initial_core;
    Line3 line;
    Line3 best_line;
    Vec3 upper;
    Vec3 lower;
    Vec3 closest;
    s32 initial_active[2];
    s32 previous_active;
    s32 current_active;
    s32 old_active;
    Vec3 *hit_result;
    s32 found = 0;
    s32 angle;
    s32 count;
    f32 best_distance;
    f32 normal_x;
    f32 normal_z;
    f32 offset_x;
    f32 offset_z;
    state.segment.first = source_state->segment.first;
    state.segment.second = source_state->segment.second;
    state.pool_selector_28 = source_state->pool_selector_28;
    state.pool_index_2c = source_state->pool_index_2c;
    state.resource_index_2e = source_state->resource_index_2e;
    state.flags_30 = source_state->flags_30;
    lower.x = upper.x = position->x;
    lower.y = upper.y = position->y;
    lower.z = position->z - lbl_803492FC;
    upper.z = lbl_80349324 + position->z;
    if ((initial_active[0] = collision_push_scan_swapped(&initial_hits[0], &lower, &upper, &state)) != 0) {
        initial_core = state.segment;
        hits[1].x = initial_hits[0].x;
        hits[1].z = initial_hits[0].z;
    }
    previous_active = initial_active[0];
    upper.x = angle_sine_16bit(0x2000);
    lower.x = position->x - upper.x;
    upper.x = position->x + lbl_80349324 * upper.x;
    upper.z = angle_cosine_16bit(0x2000);
    lower.z = position->z - upper.z;
    upper.z = position->z + lbl_80349324 * upper.z;
    if ((initial_active[1] = collision_push_scan_swapped(&initial_hits[1], &lower, &upper, &state)) != 0) {
        current_core = state.segment;
        hits[2].x = initial_hits[1].x;
        hits[2].z = initial_hits[1].z;
    }
    current_active = initial_active[1];
    hit_result = &hits[2];
    angle = 0x2000;
    count = 8;
    do {
        old_active = previous_active;
        if (previous_active != 0) {
            hits[0].x = hits[1].x;
            hits[0].z = hits[1].z;
        }
        previous_active = current_active;
        if (current_active != 0) {
            hits[1].x = hit_result->x;
            hits[1].z = hit_result->z;
            previous_core = current_core;
        }
        if (count >= 2) {
            angle += 0x2000;
            upper.x = angle_sine_16bit(angle);
            lower.x = position->x - upper.x;
            upper.x = position->x + lbl_80349324 * upper.x;
            upper.z = angle_cosine_16bit(angle);
            lower.z = position->z - upper.z;
            upper.z = position->z + lbl_80349324 * upper.z;
            current_active = collision_push_scan_swapped(hit_result, &lower, &upper, &state);
            if (current_active != 0) {
                current_core = state.segment;
            }
        } else {
            s32 initial_index = 2 - count;
            current_active = initial_active[initial_index];
            if (current_active != 0) {
                hit_result->x = initial_hits[initial_index].x;
                hit_result->z = initial_hits[initial_index].z;
                current_core.first = initial_core.first;
                current_core.second = initial_core.second;
            }
        }
        if (previous_active != 0) {
            f32 distance;
            if (current_active != 0) {
                line.start.x = hits[1].x;
                line.start.z = hits[1].z;
                line.start.y = position->y;
                line.delta.x = hit_result->x - hits[1].x;
                line.delta.y = lbl_80349310;
                line.delta.z = hit_result->z - hits[1].z;
                distance = line.delta.x * line.delta.x + line.delta.z * line.delta.z;
                if (lbl_80349328 > distance) {
                    line.start.x = previous_core.first.x;
                    line.start.z = previous_core.first.z;
                    line.start.y = position->y;
                    line.delta.x = previous_core.second.x - previous_core.first.x;
                    line.delta.y = lbl_80349310;
                    line.delta.z = previous_core.second.z - previous_core.first.z;
                }
                distance = geometry_point_line_distance(position, &line, &closest);
                if (lbl_8034932C > distance) {
                    if (found == 0) {
                        found = 1;
                        best_distance = distance;
                        best_line = line;
                        normal_x = closest.x;
                        normal_z = closest.z;
                    } else if (best_distance > distance) {
                        best_distance = distance;
                        best_line = line;
                        normal_x = closest.x;
                        normal_z = closest.z;
                    }
                }
            } else if (old_active == 0) {
                line.start.x = previous_core.first.x;
                line.start.z = previous_core.first.z;
                line.start.y = position->y;
                line.delta.x = previous_core.second.x - previous_core.first.x;
                line.delta.y = lbl_80349310;
                line.delta.z = previous_core.second.z - previous_core.first.z;
                distance = geometry_point_line_distance(position, &line, &closest);
                if (lbl_8034932C > distance) {
                    if (found == 0) {
                        found = 1;
                        best_distance = distance;
                        best_line = line;
                        normal_x = closest.x;
                        normal_z = closest.z;
                    } else if (best_distance > distance) {
                        best_distance = distance;
                        best_line = line;
                        normal_x = closest.x;
                        normal_z = closest.z;
                    }
                }
            }
        }
        count--;
    } while (count > 0);
    if (found != 0) {
        if (lbl_80349310 < best_distance) {
            normal_x = (position->x - normal_x) / best_distance;
            normal_z = (position->z - normal_z) / best_distance;
        } else {
            vector_normalise(&best_line.delta);
            matrix_transform_point(&lower, &best_line.delta, 0x4000);
            normal_x = lower.x;
            normal_z = lower.z;
        }
        {
            f32 base_x = position->x;
            offset_x = lbl_8034932C * normal_x;
            offset_z = lbl_8034932C * normal_z;
            lower.x = base_x + offset_x;
            lower.z = position->z + offset_z;
        }
        initial_active[0] = ground_floor_position(&lower, &state);
        if (collision_push_floor_open(initial_active[0], &lower, position->y, &state) == 0) {
            lower.x = position->x - offset_x;
            lower.y = position->y;
            lower.z = position->z - offset_z;
            initial_active[0] = ground_floor_position(&lower, &state);
            if (collision_push_floor_open(initial_active[0], &lower, position->y, &state) != 0) {
                normal_x = -normal_x;
                normal_z = -normal_z;
            } else {
                normal_x = lbl_80349310;
                normal_z = normal_x;
            }
        }
        motion->velocity_x_5c += lbl_80349330 * normal_x;
        motion->velocity_z_64 += lbl_80349330 * normal_z;
        {
            f32 maximum = ship_barrier_height_offset(position, source_state);
            if (lbl_80349310 < maximum) {
                f32 magnitude = math_signed_sqrt(motion->velocity_x_5c * motion->velocity_x_5c +
                                            motion->velocity_z_64 * motion->velocity_z_64);
                if (maximum < magnitude) {
                    motion->velocity_x_5c = motion->velocity_x_5c * maximum / magnitude;
                    motion->velocity_z_64 = motion->velocity_z_64 * maximum / magnitude;
                }
            }
        }
        ship_barrier_normal.x = normal_x;
        ship_barrier_distance = best_distance;
        ship_barrier_normal.z = normal_z;
    }
    return found;
}
