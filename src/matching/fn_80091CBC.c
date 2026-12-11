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

typedef struct HitPair30 {
    Hit24 hit;
    Vec3f next_position;
} HitPair30;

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
extern const f64 lbl_80348B70;
extern const f32 lbl_80348B8C;
extern const f32 lbl_80348B94;
extern const f32 lbl_80348B98;
extern const f32 lbl_80348B9C;
extern const f32 lbl_80348BA0;
extern const f32 lbl_80348BA4;
extern CameraProbeStepTowardGlobal collision_match_context;

extern f32 math_signed_sqrt(f32 value);
extern f64 fn_802629B0(f32 y, f64 x);
extern f32 math_round_away_from_zero(f32 value);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern f32 render_math_angle_function(s32 angle);
extern void matrix_transform_point(Vec3f *destination, const Vec3f *source, s32 transform);
extern s32 ground_heights_above_below(s32 selector, Hit24 *query, s32 count);
extern s32 camera_probe_height_valid(Hit24 *query);
extern void collision_list_update_world(CollisionResource *resource);
extern CollisionResource *collision_list_find_touching_mask(u16 mask, CollisionResource *excluded);

/* atan2-style pitch converted to angle units. */
static inline s32 pitch_units(f32 y, f32 x)
{
    f32 angle = (f32)fn_802629B0(y, x);

    return (s32)(lbl_80348B94 * angle);
}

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

static inline u32 collides(u16 mask, CollisionResource *resource)
{
    u32 hit = (u32)collision_list_find_touching_mask(mask, resource);

    return (hit | -hit) >> 31;
}
static inline s32 resource_blocked(CollisionResource *resource)
{
    collision_list_update_world(resource);
    return collides(0x1800, resource);
}
extern void volume_push_out(Vec3f *output, const void *a, const void *b);
extern void camera_probe_sample_heights(s32 count, Vec3f *position, Vec3f *velocity,
                        Hit24 *results);
extern s32 camera_probe_march(Vec3f *output, Segment18 *segment, Hit24 *hits);
extern s32 camera_probe_wall_crossing(Vec3f *result, const Vec3f *start,
                       const Vec3f *end, const Vec3f *reference);

#pragma fp_contract on
f32 camera_probe_step_toward(s32 rotation[3], s32 yaw_delta, const Vec3f *target,
                 CameraProbeStepTowardObject *object)
{
    Hit24 probe[2];
    Segment18 segment_a;
    Segment18 segment_b;
    Segment18 segment_c;
    Vec3f reference[2];
    Vec3f velocity;
    Vec3f current;
    Vec3f path_a;
    Vec3f path_b;
    Vec3f path_c;
    Vec3f result_a;
    Vec3f result_b;
    s32 sample;
    Hit24 *hit;
    CollisionResource *resource;
    f32 radius;
    f32 horizontal;
    f32 step_squared;
    f32 total_squared;
    f32 step_length;
    f32 selected_y;
    f32 vertical;
    f32 delta_x;
    f32 delta_z;
    s32 base_angle;
    s32 value; /* pitch in angle units, later the collision flag */
    s32 mask;

    delta_x = target->x - object->position_F0.x;
    delta_z = target->z - object->position_F0.z;
    vertical = target->y - object->position_F0.y;
    horizontal = math_signed_sqrt(delta_x * delta_x + delta_z * delta_z);
    value = pitch_units(-vertical, horizontal);
    base_angle = approach_angle(object->angle_104, value, lbl_80348B98);

    radius = object->radius_D0 * angle_cosine_16bit(base_angle);
    rotation[1] += yaw_delta;
    if (radius > horizontal) {
        f32 limit = lbl_80348B9C + horizontal;
        if (radius > limit) {
            radius = limit;
            vertical = -limit * render_math_angle_function(base_angle);
        }

        current.x = lbl_80348B58;
        current.y = vertical;
        current.z = radius;
        matrix_transform_point(&current, &current, rotation[1]);
        object->hits_1C8[0].position.x = object->position_F0.x + current.x;
        object->hits_1C8[0].position.y = object->position_F0.y + current.y;
        object->hits_1C8[0].position.z = object->position_F0.z + current.z;
        object->resource_128->position->x = object->hits_1C8[0].position.x;
        object->resource_128->position->y = object->hits_1C8[0].position.y;
        object->resource_128->position->z = object->hits_1C8[0].position.z;
        ground_heights_above_below(0, &object->hits_1C8[0], 1);
        if (camera_probe_height_valid(&object->hits_1C8[0]) == 0 ||
            resource_blocked(object->resource_128)) {
            radius = horizontal;
        }
    } else {
        vertical = -object->radius_D0 * angle_sine_16bit(base_angle);
    }

    radius /= lbl_80348B8C;
    current.x = lbl_80348B58;
    current.y = vertical / lbl_80348B8C;
    current.z = radius;
    matrix_transform_point(&current, &current, rotation[1]);

    velocity.x = object->position_F0.x;
    velocity.y = object->position_F0.y;
    velocity.z = object->position_F0.z;
    camera_probe_sample_heights(6, &velocity, &current, object->hits_1C8);

    resource = object->resource_128;
    hit = &object->hits_1C8[0];
    sample = 1;
    do {
        resource->position->x = hit[1].position.x;
        resource->position->y = hit[1].position.y;
        resource->position->z = hit[1].position.z;
        collision_list_update_world(resource);
        value = collides(0x1A00, resource);
        if (hit[1].upper_valid == 0 || value != 0) {
            break;
        }
        sample++;
        hit++;
    } while (sample < 6);

    resource->position->x = hit->position.x;
    resource->position->y = hit->position.y;
    resource->position->z = hit->position.z;
    collision_list_update_world(resource);
    value = collides(0x1800, resource);
    step_length = radius * (f32)sample;

    if (value != 0) {
        if (hit->upper_valid != 0 && value != 0) {
            f32 distance_squared;
            volume_push_out(&path_a, collision_match_context.field_10,
                       collision_match_context.field_1C);
            delta_x = resource->position->x + path_a.x - object->position_F0.x;
            delta_z = resource->position->z + path_a.z - object->position_F0.z;
            distance_squared = delta_x * delta_x + delta_z * delta_z;
            if (distance_squared < step_length * step_length) {
                f32 actual = math_signed_sqrt(distance_squared);
                f32 scale = actual / lbl_80348B8C;
                step_length = actual;
                current.x = scale * current.x / radius;
                current.y = scale * current.y / radius;
                current.z = scale * current.z / radius;
                radius = scale;
                hit->position.x =
                    object->position_F0.x + lbl_80348B8C * current.x;
                hit->position.y =
                    object->position_F0.y + lbl_80348B8C * current.y;
                hit->position.z =
                    object->position_F0.z + lbl_80348B8C * current.z;
                ground_heights_above_below(0, hit, 1);
                hit->upper_valid = camera_probe_height_valid(hit);
                value = 0;
            }
        }
        if (value != 0 && sample > 1) {
        do {
            hit--;
            resource->position->x = hit->position.x;
            resource->position->y = hit->position.y;
            resource->position->z = hit->position.z;
            collision_list_update_world(resource);
            value = collides(0x1800, resource);
            sample--;
        } while (sample > 1 && value != 0);
        step_length = radius * (f32)sample;
        }
    }

    current.x = lbl_80348B8C * current.x / radius;
    current.y = lbl_80348B8C * current.y / radius;
    current.z = lbl_80348B8C * current.z / radius;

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
    mask = 0;
    if (hit[1].upper_valid == 0 &&
        camera_probe_march(&path_a, &segment_a, hit) != 0) {
        mask = 1;
    }

    probe[0] = *hit;
    if (hit[2].upper_valid == 0) {
        probe[1].position.x = hit[2].position.x;
        probe[1].position.y = hit[2].position.y;
        probe[1].position.z = hit[2].position.z;
        if (camera_probe_march(&path_b, &segment_b, probe) != 0) {
            mask |= 2;
        }
    }
    if (hit[3].upper_valid == 0) {
        probe[1].position.x = hit[3].position.x;
        probe[1].position.y = hit[3].position.y;
        probe[1].position.z = hit[3].position.z;
        if (camera_probe_march(&path_c, &segment_c, probe) != 0) {
            mask |= 4;
        }
    }

    reference[0].x = object->position_F0.x;
    reference[0].y = object->position_F0.y;
    reference[0].z = object->position_F0.z;
    reference[1].x = hit->position.x;
    selected_y = hit->position.y;
    reference[1].y = selected_y;
    reference[1].z = hit->position.z;

    switch (mask) {
    case 0:
        break;
    case 1:
        if (camera_probe_wall_crossing(&result_a, &segment_a.start, 0, reference) != 0) {
            f32 dx = result_a.x - reference[0].x;
            f32 dz = result_a.z - reference[0].z;
            selected_y = result_a.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    case 2:
        if (camera_probe_wall_crossing(&result_a, &segment_b.start, 0, reference) != 0) {
            f32 dx = result_a.x - reference[0].x;
            f32 dz = result_a.z - reference[0].z;
            selected_y = result_a.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    case 3:
        if (camera_probe_wall_crossing(&result_a, &path_a, &path_b, reference) != 0) {
            f32 dx = result_a.x - reference[0].x;
            f32 dz = result_a.z - reference[0].z;
            selected_y = result_a.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    case 4:
        if (camera_probe_wall_crossing(&result_b, &segment_c.start, 0, reference) != 0) {
            f32 dx = result_b.x - reference[0].x;
            f32 dz = result_b.z - reference[0].z;
            selected_y = result_b.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    case 5:
        if (camera_probe_wall_crossing(&result_b, &path_a, &path_c, reference) != 0) {
            f32 dx = result_b.x - reference[0].x;
            f32 dz = result_b.z - reference[0].z;
            selected_y = result_b.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    case 6:
    {
        s32 first = camera_probe_wall_crossing(&result_a, &segment_b.start, 0, reference);
        s32 second = camera_probe_wall_crossing(&result_b, &segment_c.start, 0, reference);
        if (first != 0 && second != 0) {
            f32 adx;
            f32 bdx;
            f32 bdz;
            f32 adz;
            f32 first_distance;
            f32 second_distance;
            adx = result_a.x - reference[0].x;
            adz = result_a.z - reference[0].z;
            bdx = result_b.x - reference[0].x;
            bdz = result_b.z - reference[0].z;
            first_distance = adx * adx + adz * adz;
            second_distance = bdx * bdx + bdz * bdz;
            if (first_distance > second_distance) {
                first_distance = second_distance;
                selected_y = result_b.y;
            } else {
                selected_y = result_a.y;
            }
            step_length = math_signed_sqrt(first_distance);
        } else if (first != 0) {
            f32 dx = result_a.x - reference[0].x;
            f32 dz = result_a.z - reference[0].z;
            selected_y = result_a.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        } else if (second != 0) {
            f32 dx = result_b.x - reference[0].x;
            f32 dz = result_b.z - reference[0].z;
            selected_y = result_b.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    }
    case 7:
    {
        s32 first = camera_probe_wall_crossing(&result_a, &path_a, &path_b, reference);
        s32 second = camera_probe_wall_crossing(&result_b, &path_a, &path_c, reference);
        if (first != 0 && second != 0) {
            f32 adx;
            f32 bdx;
            f32 bdz;
            f32 adz;
            f32 first_distance;
            f32 second_distance;
            adx = result_a.x - reference[0].x;
            adz = result_a.z - reference[0].z;
            bdx = result_b.x - reference[0].x;
            bdz = result_b.z - reference[0].z;
            first_distance = adx * adx + adz * adz;
            second_distance = bdx * bdx + bdz * bdz;
            if (first_distance > second_distance) {
                first_distance = second_distance;
                selected_y = result_b.y;
            } else {
                selected_y = result_a.y;
            }
            step_length = math_signed_sqrt(first_distance);
        } else if (first != 0) {
            f32 dx = result_a.x - reference[0].x;
            f32 dz = result_a.z - reference[0].z;
            selected_y = result_a.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        } else if (second != 0) {
            f32 dx = result_b.x - reference[0].x;
            f32 dz = result_b.z - reference[0].z;
            selected_y = result_b.y;
            step_length = math_signed_sqrt(dx * dx + dz * dz);
        }
        break;
    }
    }
    vertical = object->position_F0.y - selected_y;
    } else {
        vertical = object->position_F0.y - hit->position.y;
    }

    step_squared = step_length * step_length;
    total_squared = step_squared + vertical * vertical;
    if (total_squared < lbl_80348BA0) {
        f32 minimum = lbl_80348BA4 *
                      math_signed_sqrt(lbl_80348BA0 - step_squared);
        if (minimum > -vertical) {
            vertical = -minimum;
            total_squared = minimum * minimum + step_squared;
        }
    }
    rotation[0] = pitch_units(vertical, step_length);
    return math_signed_sqrt(total_squared);
}
#pragma fp_contract reset
