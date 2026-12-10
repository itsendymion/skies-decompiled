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
    u8 pad_000[0x1B8];
    CollisionState *collision_1B8;
    RouteResource *resource_1BC;
} RouteOwner;

extern unsigned short ship_slide_surface_flags;

extern s32 field_ship_retry_position(Vec3 *position, Vec3 *direction,
                       CollisionState *collision);
extern s32 landing_spot_find(Vec3 *position, Vec3 *current,
                       Vec3 *direction, CollisionState *collision);
extern void collision_list_update_world(RouteResource *resource);
extern u32 collision_list_find_touching(u32 flags, RouteResource *resource);

s32 field_ship_settle_position(RouteOwner *owner, Vec3 *current, Vec3 *direction)
{
    Vec3 position;
    Vec3 *saved_position;
    s32 result;

    ship_slide_surface_flags = 0;
    position.x = current->x;
    position.y = current->y;
    position.z = current->z;

    result = field_ship_retry_position(&position, direction, owner->collision_1B8);
    if (result != 0) {
        saved_position = owner->resource_1BC->position_18;

        owner->resource_1BC->position_18 = &position;
        collision_list_update_world(owner->resource_1BC);
        if (collision_list_find_touching(0x4800, owner->resource_1BC) != 0) {
            result = 0;
        }
        owner->resource_1BC->position_18 = saved_position;
    }

    if (result == 0) {
        result = landing_spot_find(&position, current, direction,
                             owner->collision_1B8);
    }

    if (result == 0) {
        if (current->y != direction->y) {
            position.x = direction->x;
            position.z = direction->z;
            position.y = current->y;
            result = field_ship_retry_position(&position, direction,
                                 owner->collision_1B8);
            if (result != 0) {
                current->x = position.x;
                current->y = position.y;
                current->z = position.z;
            } else {
                current->x = direction->x;
                current->y = direction->y;
                current->z = direction->z;
            }
        } else {
            current->x = direction->x;
            current->y = direction->y;
            current->z = direction->z;
        }
    } else {
        current->x = position.x;
        current->y = position.y;
        current->z = position.z;
    }

    return result;
}
