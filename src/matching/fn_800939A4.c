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

typedef struct Segment {
    Vec3f first;
    Vec3f second;
} Segment;

typedef struct CollisionHit {
    Vec3f position;
    f32 field_0C;
    f32 field_10;
    s16 field_14;
    s16 valid_16;
    u16 flags_18;
    u16 flags_1A;
    u8 pad_1C[4];
    void *collision_20;
} CollisionHit;

typedef struct CollisionPair {
    CollisionHit first;
    CollisionHit second;
} CollisionPair;

typedef struct CollisionObject {
    u8 pad_00[0xF0];
    Vec3f position_F0;
    u8 pad_FC[0xCC];
    CollisionPair pairs_1C8[3];
} CollisionObject;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348B84;
extern const f32 lbl_80348BAC;

extern void matrix_transform_point(Vec3f *destination, const Vec3f *source, s32 angle);
extern f32 vector_normalise(Vec3f *vector);
extern s32 ground_heights_above_below(u32 selector, CollisionHit *result, s32 count);
extern s32 camera_probe_height_valid(CollisionHit *hit);
extern s32 camera_probe_march(Vec3f *output, Segment *segment, CollisionPair *probe);
extern s32 camera_probe_wall_crossing(Vec3f *result, const Vec3f *start, const Vec3f *end, const Vec3f *reference);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern s32 camera_steer_around_objects(s32 rotation, s32 angle, const Vec3f *point, CollisionObject *object);

#pragma fp_contract on
static inline f32 dot_xz(f32 a, f32 b, f32 c, f32 d)
{
    return a * b + c * d;
}

s32 camera_probe_resolve_pairs(s32 rotation, s32 angle, const Vec3f *point, CollisionObject *object)
{
    Vec3f forward;
    Vec3f side;
    Vec3f fallback_output;
    Vec3f output;
    Segment second_segment;
    Segment first_segment;
    Segment reference_segment;
    CollisionPair probe;
    s32 resolve_count;
    s32 count;
    s32 flags;
    CollisionPair *pair;
    f32 center_x;
    f32 center_y;
    f32 center_z;
    s32 bit;
    s32 pair_flags;

    center_x = object->position_F0.x;
    center_y = object->position_F0.y;
    center_z = object->position_F0.z;
    forward.x = point->x - center_x;
    forward.y = point->y - center_y;
    forward.z = point->z - center_z;
    if (angle != 0) {
        matrix_transform_point(&forward, &forward, angle);
    }

    side.x = forward.x;
    side.y = lbl_80348B58;
    side.z = forward.z;
    forward.x *= 0.25f;
    forward.y *= 0.25f;
    forward.z *= 0.25f;
    vector_normalise(&side);
    matrix_transform_point(&side, &side, 0x4000);

    side.x *= lbl_80348BAC;
    side.z *= lbl_80348BAC;
    center_x += forward.x;
    center_y += forward.y;
    center_z += forward.z;
    forward.x *= 2.0f;
    forward.y *= 2.0f;
    forward.z *= 2.0f;

    count = 2;
    pair = object->pairs_1C8;
    flags = 0;
    bit = 0x10;
    do {
        center_x += forward.x;
        center_y += forward.y;
        center_z += forward.z;
        pair->first.position.x = center_x + side.x;
        pair->first.position.y = center_y;
        pair->first.position.z = center_z + side.z;
        pair->second.position.x = center_x - side.x;
        pair->second.position.y = center_y;
        pair->second.position.z = center_z - side.z;
        ground_heights_above_below(0, &pair->first, 2);
        if (camera_probe_height_valid(&pair->first) == 0) {
            flags |= bit;
            pair->first.valid_16 = 0;
        }
        if (camera_probe_height_valid(&pair->second) == 0) {
            pair->second.valid_16 = 0;
            flags |= bit >> 1;
        }
        bit >>= 2;
        pair++;
    } while (--count > 0);

    vector_normalise(&forward);
    forward.x *= lbl_80348B84;
    forward.y *= lbl_80348B84;
    forward.z *= lbl_80348B84;
    pair->first.position.x = center_x + forward.x;
    pair->first.position.y = center_y;
    pair->first.position.z = center_z + forward.z;
    ground_heights_above_below(0, &pair->first, 1);
    if (camera_probe_height_valid(&pair->first) == 0) {
        flags |= bit;
        pair->first.valid_16 = 0;
        probe.first.position.x = point->x;
        probe.first.position.y = point->y;
        probe.first.position.z = point->z;
        ground_heights_above_below(0, &probe.first, 1);
        if (camera_probe_height_valid(&probe.first) == 0) {
            flags ^= bit;
            probe.first.valid_16 = 0;
        } else {
            probe.second.position.x = pair->first.position.x;
            probe.second.position.y = pair->first.position.y;
            probe.second.position.z = pair->first.position.z;
            if (camera_probe_march(&fallback_output, &second_segment, &probe) == 0) {
                flags ^= bit;
            }
        }
    }

    if ((flags & 1) == 0) {
        f32 pair_center_x;
        f32 pair_center_z;

        flags >>= 1;
        resolve_count = 2;
        pair_flags = flags & 3;
        do {
            pair--;
            if (pair_flags == 1 || pair_flags == 2) {
                pair_center_x = pair->first.position.x - side.x;
                pair_center_z = pair->first.position.z - side.z;
                if (pair_flags == 1) {
                    probe.first = pair->first;
                    probe.second.position.x = pair->second.position.x;
                    probe.second.position.y = pair->second.position.y;
                    probe.second.position.z = pair->second.position.z;
                } else {
                    probe.first = pair->second;
                    probe.second.position.x = pair->first.position.x;
                    probe.second.position.y = pair->first.position.y;
                    probe.second.position.z = pair->first.position.z;
                }
                if (camera_probe_march(&output, &first_segment, &probe) != 0) {
                    reference_segment.first.x = probe.first.position.x;
                    reference_segment.first.y = probe.first.position.y;
                    reference_segment.first.z = probe.first.position.z;
                    reference_segment.second.x = probe.second.position.x;
                    reference_segment.second.y = probe.second.position.y;
                    reference_segment.second.z = probe.second.position.z;
                    if (camera_probe_wall_crossing(&output, &first_segment.first, 0, &reference_segment.first) != 0) {
                        f32 output_x;
                        f32 to_output_x;

                        to_output_x = (output_x = output.x) - pair_center_x;
                        if (lbl_80348B58 >= dot_xz(pair_center_x - probe.first.position.x, to_output_x,
                                                   pair_center_z - probe.first.position.z,
                                                   output.z - pair_center_z)) {
                            angle = angle_yaw_of_xz(object->position_F0.x - output_x,
                                                object->position_F0.z - output.z);
                            angle = (s32)(u16)(angle + (0x8000 - (u16)rotation)) - 0x8000;
                            break;
                        }
                    }
                }
            }
            flags >>= 2;
            pair_flags = flags & 3;
        } while (--resolve_count > 0);
    } else {
        f32 pair_center_x;
        f32 pair_center_z;

        flags >>= 1;
        resolve_count = 2;
        pair_flags = flags & 3;
        do {
            pair--;
            if (pair_flags == 1 || pair_flags == 2) {
                pair_center_x = pair->first.position.x - side.x;
                pair_center_z = pair->first.position.z - side.z;
                if (pair_flags == 1) {
                    probe.first = pair->first;
                    probe.second.position.x = pair->second.position.x;
                    probe.second.position.y = pair->second.position.y;
                    probe.second.position.z = pair->second.position.z;
                } else {
                    probe.first = pair->second;
                    probe.second.position.x = pair->first.position.x;
                    probe.second.position.y = pair->first.position.y;
                    probe.second.position.z = pair->first.position.z;
                }
                if (camera_probe_march(&output, &first_segment, &probe) != 0) {
                    reference_segment.first.x = probe.first.position.x;
                    reference_segment.first.y = probe.first.position.y;
                    reference_segment.first.z = probe.first.position.z;
                    reference_segment.second.x = probe.second.position.x;
                    reference_segment.second.y = probe.second.position.y;
                    reference_segment.second.z = probe.second.position.z;
                    if (camera_probe_wall_crossing(&output, &fallback_output, &output, &reference_segment.first) != 0) {
                        f32 output_x;
                        f32 to_output_x;

                        to_output_x = (output_x = output.x) - pair_center_x;
                        if (lbl_80348B58 >= dot_xz(pair_center_x - probe.first.position.x, to_output_x,
                                                   pair_center_z - probe.first.position.z,
                                                   output.z - pair_center_z)) {
                            angle = angle_yaw_of_xz(object->position_F0.x - output_x,
                                                object->position_F0.z - output.z);
                            angle = (s32)(u16)(angle + (0x8000 - (u16)rotation)) - 0x8000;
                            break;
                        }
                    }
                }
            } else {
                reference_segment.first.x = object->position_F0.x;
                reference_segment.first.y = object->position_F0.y;
                reference_segment.first.z = object->position_F0.z;
                reference_segment.second.x = point->x;
                reference_segment.second.y = point->y;
                reference_segment.second.z = point->z;
                if (camera_probe_wall_crossing(&output, &second_segment.first, 0, &reference_segment.first) != 0) {
                    reference_segment.first.x = pair->first.position.x;
                    reference_segment.first.y = pair->first.position.y;
                    reference_segment.first.z = pair->first.position.z;
                    reference_segment.second.x = pair->second.position.x;
                    reference_segment.second.y = pair->second.position.y;
                    reference_segment.second.z = pair->second.position.z;
                    if (camera_probe_wall_crossing(&output, &second_segment.first, 0, &reference_segment.first) != 0) {
                        angle = angle_yaw_of_xz(object->position_F0.x - output.x,
                                            object->position_F0.z - output.z);
                        angle = (s32)(u16)(angle + (0x8000 - (u16)rotation)) - 0x8000;
                        break;
                    }
                }
            }
            flags >>= 2;
            pair_flags = flags & 3;
        } while (--resolve_count > 0);
    }

    return camera_steer_around_objects(rotation, angle, point, object);
}
#pragma fp_contract reset
