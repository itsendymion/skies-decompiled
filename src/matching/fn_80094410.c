typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Collision {
    Vec3 position;
    float lower, upper;
    s16 lower_valid, upper_valid;
    u16 lower_flags, upper_flags;
    u8 rest[8];
} Collision;

typedef struct Owner {
    u8 pad[0xF0];
    Vec3 position;
    u8 gap[0xCC];
    Collision results[4];
} Owner;

extern void matrix_transform_point(Vec3 *, const Vec3 *, int);
extern void vector_normalise(Vec3 *);
extern int ground_heights_above_below(u32, Collision *, int);
extern int camera_probe_height_valid(Collision *);
extern int camera_probe_march(Vec3 *, Vec3 *, Collision *);
extern int camera_probe_wall_crossing(Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern int angle_yaw_of_xz(float, float);
extern void camera_find_clear_heading(int, int, Vec3 *, Owner *);

#pragma fp_contract on
static inline float dot_xz(float a, float b, float c, float d)
{
    return a * b + c * d;
}

void camera_probe_path_sides(int selector, int angle, Vec3 *destination, Owner *owner)
{
    Collision query[2];
    Vec3 contact[2];
    Vec3 segment[2];
    Vec3 delta;
    Vec3 direction;
    Vec3 hit;
    Vec3 current;
    int flags;
    int count;
    int bit;
    Collision *result;
    int side;

    current.x = owner->position.x;
    current.y = owner->position.y;
    current.z = owner->position.z;
    delta.x = destination->x - current.x;
    delta.y = destination->y - current.y;
    delta.z = destination->z - current.z;
    if (angle)
        matrix_transform_point(&delta, &delta, angle);
    direction.x = delta.x;
    direction.y = 0.0f;
    direction.z = delta.z;
    delta.x *= 0.25f;
    delta.y *= 0.25f;
    delta.z *= 0.25f;
    vector_normalise(&direction);
    matrix_transform_point(&direction, &direction, 0x4000);
    direction.x *= 8.0f;
    direction.z *= 8.0f;
    current.x += delta.x;
    current.y += delta.y;
    current.z += delta.z;

    /* Probe both sides of the path at two points ahead. */
    result = owner->results;
    count = 2;
    flags = 0;
    bit = 1;
    do {
        current.x += delta.x;
        current.y += delta.y;
        current.z += delta.z;
        result[0].position.x = current.x + direction.x;
        result[0].position.y = current.y;
        result[0].position.z = current.z + direction.z;
        result[1].position.x = current.x - direction.x;
        result[1].position.y = current.y;
        result[1].position.z = current.z - direction.z;
        ground_heights_above_below(0, result, 2);
        if (camera_probe_height_valid(result) == 0) {
            flags |= bit;
            result[0].upper_valid = 0;
        }
        if (camera_probe_height_valid(result + 1) == 0) {
            result[1].upper_valid = 0;
            flags |= bit << 1;
        }
        bit <<= 2;
        result += 2;
    } while (--count > 0);

    /* One-sided block: steer away from the wall that was hit. */
    result = owner->results;
    count = 2;
    current.x = owner->position.x + delta.x;
    current.z = owner->position.z + delta.z;
    side = flags & 3;
    do {
        current.x += delta.x;
        current.z += delta.z;
        if (side == 1 || side == 2) {
            if (side == 1) {
                query[0] = result[1];
                query[1].position.x = result[0].position.x;
                query[1].position.y = result[0].position.y;
                query[1].position.z = result[0].position.z;
            } else {
                query[0] = result[0];
                query[1].position.x = result[1].position.x;
                query[1].position.y = result[1].position.y;
                query[1].position.z = result[1].position.z;
            }
            if (camera_probe_march(&hit, contact, query) != 0) {
                segment[0].x = query[0].position.x;
                segment[0].y = query[0].position.y;
                segment[0].z = query[0].position.z;
                segment[1].x = query[1].position.x;
                segment[1].y = query[1].position.y;
                segment[1].z = query[1].position.z;
                if (camera_probe_wall_crossing(&hit, contact, 0, segment) != 0) {
                    float hit_x;
                    float to_hit_x;

                    to_hit_x = (hit_x = hit.x) - current.x;
                    if (0.0f >= dot_xz(current.x - query[0].position.x, to_hit_x,
                                       current.z - query[0].position.z, hit.z - current.z)) {
                        angle = angle_yaw_of_xz(owner->position.x - hit_x, owner->position.z - hit.z);
                        angle = (int)(u16)(angle + (0x8000 - (u16)selector)) - 0x8000;
                        break;
                    }
                }
            }
        }
        flags >>= 2;
        result += 2;
        --count;
        side = flags & 3;
    } while (count > 0);

    camera_find_clear_heading(selector, angle, destination, owner);
}
#pragma fp_contract reset
