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

typedef struct CollisionState {
    u32 words[9];
    u16 flags;
    u8 tail[0xE];
} CollisionState;

typedef struct RouteResource {
    u8 pad_00[0x18];
    Vec3 *position_18;
    u8 pad_1C[4];
    u32 *rotation_20;
} RouteResource;

typedef struct RouteOwner {
    u8 pad_000[0x38];
    Vec3 position_38;
    u8 pad_044[0x174];
    CollisionState *collision_1B8;
    RouteResource *resource_1BC;
} RouteOwner;

typedef struct CollisionGuard {
    CollisionState *collision;
    s32 ok;
} CollisionGuard;

extern const Vec3 route_actor_probe_search;
extern const f32 lbl_80349A28;
extern const f32 lbl_80349A3C;

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, u32 x, u32 y, u32 z);
extern void matrix_transform_point_checked(void *matrix, Vec3 *input, Vec3 *output);
extern void collision_list_update_world(RouteResource *resource);
extern u32 collision_list_find_touching(u32 flags, RouteResource *resource);
extern s32 ground_floor_position(Vec3 *position, CollisionState *collision);
extern f32 vector_length(Vec3 *vector);
extern void render_matrix_rotate_y(void *matrix, s32 angle);

s32 route_actor_probe_move(RouteOwner *owner, Vec3 *position, Vec3 *direction) {
    u8 matrix[0x4C];
    CollisionState saved_collision;
    Vec3 candidate;
    Vec3 transformed;
    Vec3 offset;
    Vec3 search = route_actor_probe_search;
    f32 saved_x;
    f32 saved_y;
    f32 saved_z;
    u32 saved_rx;
    u32 saved_ry;
    u32 saved_rz;
    s32 count;
    s32 result = 0;

    if (owner != 0 && owner->resource_1BC != 0 &&
        owner->collision_1B8 != 0 && position != 0 && direction != 0) {
    {
    CollisionState *snapshot_collision = owner->collision_1B8;
    saved_collision = *snapshot_collision;
    }
    saved_x = owner->resource_1BC->position_18->x;
    saved_y = owner->resource_1BC->position_18->y;
    saved_z = owner->resource_1BC->position_18->z;
    saved_rx = owner->resource_1BC->rotation_20[0];
    saved_ry = owner->resource_1BC->rotation_20[1];
    saved_rz = owner->resource_1BC->rotation_20[2];

    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, *(u32 *)&position->x, *(u32 *)&position->y,
                 *(u32 *)&position->z);
    matrix_transform_point_checked(matrix, direction, &offset);

    candidate.x = owner->position_38.x + offset.x;
    candidate.y = owner->position_38.y + offset.y;
    candidate.z = owner->position_38.z + offset.z;

    owner->resource_1BC->position_18->x = candidate.x;
    owner->resource_1BC->position_18->y = candidate.y;
    owner->resource_1BC->position_18->z = candidate.z;
    owner->resource_1BC->rotation_20[0] = *(u32 *)&position->x;
    owner->resource_1BC->rotation_20[1] = *(u32 *)&position->y;
    owner->resource_1BC->rotation_20[2] = *(u32 *)&position->z;
    collision_list_update_world(owner->resource_1BC);

    if (collision_list_find_touching(0x2800, owner->resource_1BC) == 0) {
        CollisionGuard initial;

        initial.ok = 0;
        initial.collision = owner->collision_1B8;

        if (&candidate != 0 && initial.collision != 0) {
            if (ground_floor_position(&candidate, initial.collision) == 1) {
                if ((initial.collision->flags & 0x2800) != 0x2800) {
                    initial.ok = 1;
                }
            }
        }

        if (initial.ok != 0) {
        f32 magnitude = vector_length(direction);

        if (lbl_80349A28 != magnitude) {
            search.x = lbl_80349A3C * direction->x / magnitude;
            search.y = lbl_80349A3C * direction->y / magnitude;
            search.z = lbl_80349A3C * direction->z / magnitude;
        }

        render_matrix_rotate_y(matrix, -0x2000);
        count = 0;
        do {
            matrix_transform_point_checked(matrix, &search, &offset);
            transformed.x = candidate.x + offset.x;
            transformed.y = candidate.y + offset.y;
            transformed.z = candidate.z + offset.z;

            {
                CollisionGuard probe;

                probe.ok = 0;
                probe.collision = owner->collision_1B8;

                if (&transformed != 0 && probe.collision != 0) {
                    if (ground_floor_position(&transformed, probe.collision) == 1) {
                        if ((probe.collision->flags & 0x2800) != 0x2800) {
                            probe.ok = 1;
                        }
                    }
                }

                if (probe.ok == 0) {
                break;
                }
            }

            count++;
            render_matrix_rotate_y(matrix, 0xCCC);
        } while (count < 5);

        if (count == 5) {
            result = 1;
        }
        }
    }

    *owner->collision_1B8 = saved_collision;
    owner->resource_1BC->position_18->x = saved_x;
    owner->resource_1BC->position_18->y = saved_y;
    owner->resource_1BC->position_18->z = saved_z;
    owner->resource_1BC->rotation_20[0] = saved_rx;
    owner->resource_1BC->rotation_20[1] = saved_ry;
    owner->resource_1BC->rotation_20[2] = saved_rz;
    collision_list_update_world(owner->resource_1BC);
    }

    return result;
}
