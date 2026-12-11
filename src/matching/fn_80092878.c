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

typedef struct Hit24 {
    Vec3f position;
    f32 lower;
    f32 upper;
    s16 lower_valid;
    s16 upper_valid;
    u16 lower_flags;
    u16 upper_flags;
    u8 pad_1C[8];
} Hit24;

typedef struct Segment18 {
    Vec3f start;
    Vec3f end;
} Segment18;

typedef struct CollisionResource {
    u8 pad_00[0x18];
    Vec3f *position;
} CollisionResource;

typedef struct CameraProbeStepTowardObject {
    u8 pad_000[0xD0];
    f32 radius_D0;
    u8 pad_0D4[0x1C];
    Vec3f position_F0;
    u8 pad_0FC[8];
    s32 angle_104;
    u8 pad_108[0x20];
    CollisionResource *resource_128;
    u8 pad_12C[0x9C];
    Hit24 hits_1C8[6];
} CameraProbeStepTowardObject;

typedef struct CameraProbeStepTowardGlobal {
    u8 pad_00[0x10];
    void *field_10;
    u8 pad_14[8];
    void *field_1C;
} CameraProbeStepTowardGlobal;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348B94;
extern const f32 lbl_80348B98;
extern const f32 lbl_80348B9C;
extern const f32 lbl_80348BA0;
extern CameraProbeStepTowardGlobal collision_match_context;

extern f32 math_signed_sqrt(f32 value);
extern f64 fn_802629B0(f32 y, f64 x);
extern f32 math_round_away_from_zero(f32 value);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern f32 render_math_angle_function(s32 angle);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern void matrix_transform_point(Vec3f *destination, const Vec3f *source, s32 transform);
extern s32 ground_heights_above_below(s32 selector, Hit24 *query, s32 count);
extern s32 camera_probe_height_valid(Hit24 *query);
extern void collision_list_update_world(CollisionResource *resource);
extern s32 collision_list_find_touching_mask(s32 flags, CollisionResource *resource);

/* angle_ease_toward's angle approach (same camera unit), inlined. */
static inline s32 approach_angle(s32 target, s32 current, f32 step)
{
    s32 difference;

    difference = (u16)(target + (0x8000 - (u16)current)) - 0x8000;
    if (difference == 0) {
        return target;
    }
    target = current + (s32)math_round_away_from_zero((f32)difference / step);
    return target;
}

static inline u32 collides(CollisionResource *resource)
{
    u32 result = (u32)collision_list_find_touching_mask(0x1800, resource);

    return (result | -result) >> 31;
}
extern void volume_push_out(Vec3f *output, const void *a, const void *b);
extern void camera_probe_sample_heights(s32 count, Vec3f *position, Vec3f *velocity,
                        Hit24 *results);
extern s32 camera_probe_march(Vec3f *output, Segment18 *segment, Hit24 *hits);
extern s32 camera_probe_wall_crossing(Vec3f *result, const Vec3f *start,
                       const Vec3f *end, const Vec3f *reference);

#pragma fp_contract on
f32 camera_probe_resolve(s32 rotation[3], s32 yaw_delta, const Vec3f *target,
                 CameraProbeStepTowardObject *object)
{
    Vec3f velocity;
    Vec3f current;
    Vec3f path_a;
    Hit24 *hit;
    CollisionResource *resource;
    f32 step_length;
    f32 horizontal;
    f32 radius;
    f32 radius_squared;
    f32 vertical;
    f32 total_squared;
    f32 angle;
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;
    s32 base_angle;
    s32 value; /* pitch in angle units, later the collision flag */
    s32 sample;
    s32 mask;

    delta_x = target->x - object->position_F0.x;
    delta_z = target->z - object->position_F0.z;
    delta_y = target->y - object->position_F0.y;
    horizontal = math_signed_sqrt(delta_x * delta_x + delta_z * delta_z);
    angle = (f32)fn_802629B0(-delta_y, horizontal);
    value = (s32)(lbl_80348B94 * angle);
    base_angle = approach_angle(object->angle_104, value, lbl_80348B98);

    radius = object->radius_D0 * angle_cosine_16bit(base_angle);
    {
        f32 limit = lbl_80348B9C + horizontal;
        if (radius > limit) {
            radius = limit;
            vertical = -limit * render_math_angle_function(base_angle);
        } else {
            vertical = -object->radius_D0 * angle_sine_16bit(base_angle);
        }
    }

    step_length = radius / 6.0f;
    current.x = lbl_80348B58;
    current.y = vertical / 6.0f;
    current.z = step_length;
    rotation[1] += yaw_delta;
    matrix_transform_point(&current, &current, rotation[1]);

    velocity.x = object->position_F0.x;
    velocity.y = object->position_F0.y;
    velocity.z = object->position_F0.z;
    camera_probe_sample_heights(6, &velocity, &current, object->hits_1C8);

    resource = object->resource_128;
    hit = &object->hits_1C8[5];
    resource->position->x = hit->position.x;
    resource->position->y = hit->position.y;
    resource->position->z = hit->position.z;
    collision_list_update_world(resource);
    value = collides(resource);

    if (hit->upper_valid == 0 || value != 0) {
        if (hit->upper_valid != 0 && value != 0) {
            f32 distance_squared;
            volume_push_out(&path_a, collision_match_context.field_10,
                       collision_match_context.field_1C);
            horizontal =
                resource->position->x + path_a.x - object->position_F0.x;
            distance_squared =
                resource->position->z + path_a.z - object->position_F0.z;
            distance_squared = horizontal * horizontal +
                               distance_squared * distance_squared;
            if (distance_squared < radius * radius) {
                f32 actual = math_signed_sqrt(distance_squared);
                f32 scale = actual / 6.0f;
                current.x = scale * current.x / step_length;
                current.y = scale * current.y / step_length;
                current.z = scale * current.z / step_length;
                radius = actual;
                step_length = scale;
                hit->position.x =
                    object->position_F0.x + 6.0f * current.x;
                hit->position.y =
                    object->position_F0.y + 6.0f * current.y;
                hit->position.z =
                    object->position_F0.z + 6.0f * current.z;
                ground_heights_above_below(0, hit, 1);
                hit->upper_valid = camera_probe_height_valid(hit);
                resource->position->x = hit->position.x;
                resource->position->y = hit->position.y;
                resource->position->z = hit->position.z;
                collision_list_update_world(resource);
                value = collides(resource);
            }
        } else if (radius > horizontal) {
            current.y /= step_length;
            if (yaw_delta == 0) {
                hit->position.x = target->x;
                hit->position.y = velocity.y + 6.0f * current.y *
                                                      horizontal / radius;
                hit->position.z = target->z;
            } else {
                hit->position.x = target->x - object->position_F0.x;
                hit->position.y = velocity.y + 6.0f * current.y *
                                                      horizontal / radius;
                hit->position.z = target->z - object->position_F0.z;
                matrix_transform_point(&hit->position, &hit->position, -yaw_delta);
                hit->position.x += object->position_F0.x;
                hit->position.z += object->position_F0.z;
            }
            ground_heights_above_below(0, hit, 1);
            if (camera_probe_height_valid(hit) == 0) {
                hit->upper_valid = 0;
                radius = horizontal;
                step_length = horizontal / 6.0f;
            }
            resource->position->x = hit->position.x;
            resource->position->y = hit->position.y;
            resource->position->z = hit->position.z;
            collision_list_update_world(resource);
            value = collides(resource);
        }

        if (hit->upper_valid == 0 || value != 0) {
            sample = 5;
            do {
                hit--;
                resource->position->x = hit->position.x;
                resource->position->y = hit->position.y;
                resource->position->z = hit->position.z;
                collision_list_update_world(resource);
                value = collides(resource);
                sample--;
            } while (sample > 0 &&
                     (hit->upper_valid == 0 || value != 0));
            {
                f32 dx = hit->position.x - object->position_F0.x;
                f32 dz = hit->position.z - object->position_F0.z;
                radius = math_signed_sqrt(dx * dx + dz * dz);
            }
        }
    }

    current.x = 6.0f * current.x / step_length;
    current.y = 6.0f * current.y / step_length;
    current.z = 6.0f * current.z / step_length;

    hit[1].position.x = hit->position.x + current.x;
    hit[1].position.y = hit->position.y + current.y;
    hit[1].position.z = hit->position.z + current.z;
    ground_heights_above_below(0, &hit[1], 1);
    if (camera_probe_height_valid(&hit[1]) == 0) {
        hit[1].upper_valid = 0;
    }

    matrix_transform_point(&current, &current, 0x4000);
    current.x *= lbl_80348B9C;
    current.z *= lbl_80348B9C;

    hit[2].position.x = hit->position.x + current.x;
    hit[2].position.y = hit->position.y;
    hit[2].position.z = hit->position.z + current.z;
    ground_heights_above_below(0, &hit[2], 1);
    if (camera_probe_height_valid(&hit[2]) == 0) {
        hit[2].upper_valid = 0;
    }

    hit[3].position.x = hit->position.x - current.x;
    hit[3].position.y = hit->position.y;
    hit[3].position.z = hit->position.z - current.z;
    ground_heights_above_below(0, &hit[3], 1);
    if (camera_probe_height_valid(&hit[3]) == 0) {
        hit[3].upper_valid = 0;
    }

    if (hit->upper_valid != 0) {
        Vec3f path_b;
        Vec3f path_c;
        Vec3f result_a;
        Vec3f result_b;
        Segment18 segment_a;
        Segment18 segment_b;
        Segment18 segment_c;
        Vec3f reference[2];
        Hit24 copied[2];
        f32 side_x;
        f32 side_z;
        mask = 0;
        if (hit[1].upper_valid == 0 &&
            camera_probe_march(&path_a, &segment_a, hit) != 0) {
            mask = 1;
        }

        copied[0] = *hit;
        if (hit[2].upper_valid == 0) {
            copied[1].position.x = hit[2].position.x;
            copied[1].position.y = hit[2].position.y;
            copied[1].position.z = hit[2].position.z;
            if (camera_probe_march(&path_b, &segment_b, copied) != 0) {
                mask |= 2;
            }
        }
        if (hit[3].upper_valid == 0) {
            copied[1].position.x = hit[3].position.x;
            copied[1].position.y = hit[3].position.y;
            copied[1].position.z = hit[3].position.z;
            if (camera_probe_march(&path_c, &segment_c, copied) != 0) {
                mask |= 4;
            }
        }

        vertical = hit->position.y;

        switch (mask) {
        case 0:
            break;
        case 1:
            reference[0].x = object->position_F0.x;
            reference[0].y = object->position_F0.y;
            reference[0].z = object->position_F0.z;
            reference[1].x = hit->position.x;
            reference[1].y = hit->position.y;
            reference[1].z = hit->position.z;
            if (camera_probe_wall_crossing(&result_a, &segment_a.start, 0, reference) != 0) {
                f32 dx = result_a.x - object->position_F0.x;
                f32 dz = result_a.z - object->position_F0.z;
                vertical = result_a.y;
                radius = math_signed_sqrt(dx * dx + dz * dz);
            }
            break;
        case 2:
            reference[0].x = hit[3].position.x;
            reference[0].y = hit[3].position.y;
            reference[0].z = hit[3].position.z;
            reference[1].x = hit[2].position.x;
            reference[1].y = hit[2].position.y;
            reference[1].z = hit[2].position.z;
            if (camera_probe_wall_crossing(&result_a, &segment_b.start, 0, reference) != 0) {
                side_x = reference[0].x - result_a.x;
                side_z = reference[0].z - result_a.z;
                current.x = hit->position.x - result_a.x;
                current.z = hit->position.z - result_a.z;
                if (lbl_80348B58 >= side_x * current.x + side_z * current.z) {
                    rotation[1] = angle_yaw_of_xz(object->position_F0.x - result_a.x,
                                              object->position_F0.z - result_a.z);
                }
            }
            break;
        case 3:
            reference[0].x = hit[3].position.x;
            reference[0].y = hit[3].position.y;
            reference[0].z = hit[3].position.z;
            reference[1].x = hit[2].position.x;
            reference[1].y = hit[2].position.y;
            reference[1].z = hit[2].position.z;
            if (camera_probe_wall_crossing(&result_a, &path_a, &path_b, reference) != 0) {
                side_x = hit->position.x - result_a.x;
                side_z = hit->position.z - result_a.z;
                current.x = reference[0].x - result_a.x;
                current.z = reference[0].z - result_a.z;
                if (lbl_80348B58 >= side_x * current.x + side_z * current.z) {
                    rotation[1] = angle_yaw_of_xz(object->position_F0.x - result_a.x,
                                              object->position_F0.z - result_a.z);
                }
            }
            reference[0].x = object->position_F0.x;
            reference[0].y = object->position_F0.y;
            reference[0].z = object->position_F0.z;
            reference[1].x = hit->position.x;
            reference[1].y = hit->position.y;
            reference[1].z = hit->position.z;
            if (camera_probe_wall_crossing(&result_a, &segment_a.start, 0, reference) != 0) {
                f32 dx = result_a.x - object->position_F0.x;
                f32 dz = result_a.z - object->position_F0.z;
                vertical = result_a.y;
                radius = math_signed_sqrt(dx * dx + dz * dz);
            }
            break;
        case 4:
            reference[0].x = hit[2].position.x;
            reference[0].y = hit[2].position.y;
            reference[0].z = hit[2].position.z;
            reference[1].x = hit[3].position.x;
            reference[1].y = hit[3].position.y;
            reference[1].z = hit[3].position.z;
            if (camera_probe_wall_crossing(&result_b, &segment_c.start, 0, reference) != 0) {
                side_x = reference[0].x - result_b.x;
                side_z = reference[0].z - result_b.z;
                current.x = hit->position.x - result_b.x;
                current.z = hit->position.z - result_b.z;
                if (lbl_80348B58 >= side_x * current.x + side_z * current.z) {
                    rotation[1] = angle_yaw_of_xz(object->position_F0.x - result_b.x,
                                              object->position_F0.z - result_b.z);
                }
            }
            break;
        case 5:
            reference[0].x = hit[2].position.x;
            reference[0].y = hit[2].position.y;
            reference[0].z = hit[2].position.z;
            reference[1].x = hit[3].position.x;
            reference[1].y = hit[3].position.y;
            reference[1].z = hit[3].position.z;
            if (camera_probe_wall_crossing(&result_b, &path_a, &path_c, reference) != 0) {
                side_x = hit->position.x - result_b.x;
                side_z = hit->position.z - result_b.z;
                current.x = reference[0].x - result_b.x;
                current.z = reference[0].z - result_b.z;
                if (lbl_80348B58 >= side_x * current.x + side_z * current.z) {
                    rotation[1] = angle_yaw_of_xz(object->position_F0.x - result_b.x,
                                              object->position_F0.z - result_b.z);
                }
            }
            reference[0].x = object->position_F0.x;
            reference[0].y = object->position_F0.y;
            reference[0].z = object->position_F0.z;
            reference[1].x = hit->position.x;
            reference[1].y = hit->position.y;
            reference[1].z = hit->position.z;
            if (camera_probe_wall_crossing(&result_a, &segment_a.start, 0, reference) != 0) {
                f32 dx = result_a.x - object->position_F0.x;
                f32 dz = result_a.z - object->position_F0.z;
                vertical = result_a.y;
                radius = math_signed_sqrt(dx * dx + dz * dz);
            }
            break;
        case 6:
            path_b.x = (path_b.x + path_c.x) / 2.0f;
            path_b.z = (path_b.z + path_c.z) / 2.0f;
            rotation[1] = angle_yaw_of_xz(object->position_F0.x - path_b.x,
                                      object->position_F0.z - path_b.z);
            vertical = hit->position.y;
            break;
        case 7:
        {
            s32 first;
            s32 second;
            reference[0].x = object->position_F0.x;
            reference[0].y = object->position_F0.y;
            reference[0].z = object->position_F0.z;
            reference[1].x = hit->position.x;
            reference[1].y = hit->position.y;
            reference[1].z = hit->position.z;
            first = camera_probe_wall_crossing(&result_a, &path_a, &path_b, reference);
            second = camera_probe_wall_crossing(&result_b, &path_a, &path_c, reference);
            if (first != 0 && second != 0) {
                f32 adx;
                f32 bdx;
                f32 bdz;
                f32 adz;
                f32 first_distance;
                f32 second_distance;
                adx = result_a.x - object->position_F0.x;
                adz = result_a.z - object->position_F0.z;
                bdx = result_b.x - object->position_F0.x;
                bdz = result_b.z - object->position_F0.z;
                first_distance = adx * adx + adz * adz;
                second_distance = bdx * bdx + bdz * bdz;
                if (first_distance > second_distance) {
                    first_distance = second_distance;
                    vertical = result_b.y;
                } else {
                    vertical = result_a.y;
                }
                radius = math_signed_sqrt(first_distance);
            } else if (first != 0) {
                f32 dx = result_a.x - object->position_F0.x;
                f32 dz = result_a.z - object->position_F0.z;
                vertical = result_a.y;
                radius = math_signed_sqrt(dx * dx + dz * dz);
            } else if (second != 0) {
                f32 dx = result_b.x - object->position_F0.x;
                f32 dz = result_b.z - object->position_F0.z;
                vertical = result_b.y;
                radius = math_signed_sqrt(dx * dx + dz * dz);
            }
            break;
        }
        }
        vertical = object->position_F0.y - vertical;
    } else {
        vertical = object->position_F0.y - hit->position.y;
    }

    radius_squared = radius * radius;
    total_squared = radius_squared + vertical * vertical;
    if (total_squared < lbl_80348BA0) {
        f32 minimum = 0.5f *
                      math_signed_sqrt(lbl_80348BA0 - radius_squared);
        if (minimum > -vertical) {
            vertical = -minimum;
            total_squared = minimum * minimum + radius_squared;
        }
    }
    angle = (f32)fn_802629B0(vertical, radius);
    rotation[0] = (s32)(lbl_80348B94 * angle);
    return math_signed_sqrt(total_squared);
}
#pragma fp_contract reset
