typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct CollisionCandidate {
    u8 pad_00[0x24];
    u16 flags_24;
    u8 pad_26[0xA];
    u16 field_30;
} CollisionCandidate;

extern u32 floor_mesh_id_pair[];
extern s32 ground_floor_named_mesh(Vec3 *position, CollisionCandidate *candidate,
                        s32 limit, u16 resource_id);
extern double __fabs(double value);

s32 sky_surface_probe(Vec3 *position, u16 *surface_flags,
                 CollisionCandidate *candidate)
{
    CollisionCandidate second_candidate;
    Vec3 first_position;
    Vec3 second_position;
    s32 hits;
    s32 result;
    f32 near_distance;
    f32 far_distance;
    double near_value;
    double far_value;

    result = 1;
    first_position.x = position->x;
    first_position.y = position->y;
    first_position.z = position->z;
    hits = ground_floor_named_mesh(&first_position, candidate, 0xffff,
                       (u16)floor_mesh_id_pair[0]) != 0;

    second_position.x = position->x;
    second_position.y = position->y;
    second_position.z = position->z;
    second_candidate.field_30 = 4;
    if (ground_floor_named_mesh(&second_position, &second_candidate, 0xffff,
                    (u16)floor_mesh_id_pair[1]) != 0) {
        hits |= 2;
    }

    if (hits == 3) {
        near_value = __fabs(second_position.y - position->y);
        far_value = __fabs(first_position.y - position->y);
        near_distance = near_value;
        far_distance = far_value;
        if (far_distance > near_distance) {
            hits = 2;
        } else {
            hits = 1;
        }
    }

    if (hits == 1) {
        if (first_position.y > position->y) {
            position->y = first_position.y;
            if (surface_flags != 0) {
                *surface_flags = candidate->flags_24;
            }
        }
    } else if (hits == 2) {
        if (second_position.y < position->y) {
            position->y = second_position.y;
            if (surface_flags != 0) {
                *surface_flags = second_candidate.flags_24;
            }
        }
    } else {
        result = 0;
    }

    return result;
}
