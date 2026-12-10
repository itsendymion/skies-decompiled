typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct CollisionState CollisionState;

typedef struct RouteResource {
    u8 pad_00[0x18];
    Vec3 *position_18;
} RouteResource;

typedef struct RouteOwner {
    u8 pad_000[0x1BC];
    RouteResource *resource_1BC;
} RouteOwner;

extern s32 angle_undefined_flags[];
extern RouteOwner *player_actor;
extern const f32 lbl_80349E10;

extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern f32 math_signed_sqrt(f32 value);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
extern void matrix_transform_point(Vec3 *destination, const Vec3 *source,
                         s32 transform);
extern s32 field_ship_retry_position(Vec3 *position, Vec3 *direction,
                       CollisionState *collision);
extern void collision_list_update_world(RouteResource *resource);
extern u32 collision_list_find_touching(u32 flags, RouteResource *resource);

s32 landing_spot_find(Vec3 *position, Vec3 *current, Vec3 *direction,
                CollisionState *collision)
{
    Vec3 offset;
    Vec3 candidate;
    f32 vertical;
    f32 distance;
    f32 scale;
    s32 result;
    s32 angle;
    s32 current_angle;
    s32 sample;
    RouteResource *resource;
    Vec3 *saved_position;

    result = 0;
    offset.x = current->x - direction->x;
    offset.y = current->y - direction->y;
    offset.z = current->z - direction->z;
    vertical = offset.y;

    angle = angle_yaw_of_xz(offset.x, offset.z);
    if (angle_undefined_flags[1] == 0) {
        distance = math_signed_sqrt(offset.x * offset.x + offset.z * offset.z);
        scale = lbl_80349E10 * distance;
        distance = -distance;

        resource = player_actor->resource_1BC;
        saved_position = resource->position_18;
        resource->position_18 = &candidate;

        sample = 1;
        current_angle = 0x400;
        while (sample < 0x10) {
            offset.x = scale * angle_sine_16bit(current_angle);
            offset.z = angle_cosine_16bit(current_angle);
            offset.y = offset.z * vertical;
            offset.z *= distance;
            matrix_transform_point(&offset, &offset, angle);
            candidate.x = offset.x + direction->x;
            candidate.y = offset.y + direction->y;
            candidate.z = offset.z + direction->z;

            result = field_ship_retry_position(&candidate, direction, collision);
            if (result != 0) {
                collision_list_update_world(resource);
                if (collision_list_find_touching(0x4800, resource) == 0) {
                    break;
                }
            }

            offset.x = scale * angle_sine_16bit(-current_angle);
            offset.z = distance * angle_cosine_16bit(-current_angle);
            matrix_transform_point(&offset, &offset, angle);
            candidate.x = offset.x + direction->x;
            candidate.y = offset.y + direction->y;
            candidate.z = offset.z + direction->z;

            result = field_ship_retry_position(&candidate, direction, collision);
            if (result != 0) {
                collision_list_update_world(resource);
                if (collision_list_find_touching(0x4800, resource) != 0) {
                    result = 0;
                } else {
                    break;
                }
            }

            sample += 1;
            current_angle += 0x400;
        }

        if (result != 0) {
            position->x = candidate.x;
            position->y = candidate.y;
            position->z = candidate.z;
        }
        resource->position_18 = saved_position;
    }

    return result;
}
