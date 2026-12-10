typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Angles {
    s32 x;
    s32 y;
    s32 z;
} Angles;

typedef struct Fn800F34B0Parameters {
    u8 pad_00[0x2C];
    u32 scale_2C;
} Fn800F34B0Parameters;

typedef struct Fn800F34B0Controller {
    u8 pad_00[0x10];
    Fn800F34B0Parameters *parameters_10;
    u8 pad_14[0x30];
    Vec3 position_44;
} Fn800F34B0Controller;

typedef struct Fn800F34B0Owner {
    u8 pad_000[0x38];
    Vec3 position_38;
    u8 pad_044[0x120];
    f32 speed_164;
    u8 pad_168[0x60];
    Fn800F34B0Controller *controller_1C8;
} Fn800F34B0Owner;

extern Vec3 route_actor_move_probe_step;
extern Vec3 route_actor_offset_vector;

extern void actor_record_rotation_angles(const Fn800F34B0Owner *owner, Angles *angles);
extern s32 route_actor_probe_move(const Fn800F34B0Owner *owner, Angles *angles, Vec3 *direction);
extern u32 game_rand(void);
extern s32 route_parameter_count_at_least(Fn800F34B0Owner *owner, u32 threshold);
extern void record_rotate_point_by_angles(Vec3 *scale, Vec3 *out, s32 x, s32 y, s32 z);
extern s32 points_within_xz_distance(Vec3 *from, Vec3 *to, f32 radius);

/* Nonzero when the collision probe lets the owner move along the angles. */
static inline s32 move_toward(const Fn800F34B0Owner *owner, f32 speed, Angles *angles)
{
    s32 moved = 0;

    if (owner != 0) {
        route_actor_move_probe_step.z = speed;
        if (route_actor_probe_move(owner, angles, &route_actor_move_probe_step) != 0) {
            moved = 1;
        }
    }
    return moved;
}

/* Sets *moved when the owner can step in the given quarter-turn direction. */
static inline void try_move(const Fn800F34B0Owner *owner, u8 direction, s32 *moved)
{
    *moved = 0;
    if (owner != 0 && owner->controller_1C8 != 0) {
        Angles angles;

        actor_record_rotation_angles(owner, &angles);
        angles.y += direction << 15;
        if (move_toward(owner, owner->speed_164, &angles)) {
            *moved = 1;
        }
    }
}

/* Point at the given distance from the controller along the angles. */
static inline void offset_point(Vec3 *out, Fn800F34B0Controller *controller, Angles *angles, f32 distance)
{
    Vec3 offset;

    if (angles != 0) {
        route_actor_offset_vector.z = distance;
        record_rotate_point_by_angles(&route_actor_offset_vector, &offset, angles->x, angles->y, angles->z);
        out->x = controller->position_44.x + offset.x;
        out->y = 0.0f;
        out->z = controller->position_44.z + offset.z;
    }
}

/* Picks the fallback direction: the opposite of a straight move (0 -> 1,
 * otherwise 0) when the owner is not yet within half a step of that
 * direction's goal point, else the original direction; 2 without an owner. */
static inline s32 pick_next(Fn800F34B0Owner *owner, u8 direction, Vec3 *target_out)
{
    Fn800F34B0Controller *controller;
    s32 result = 2;

    if (owner != 0) {
        u8 next = direction == 0;

        /* Goal point (retail keeps this repeated owner test as a second branch). */
        if (owner != 0) {
            if (route_parameter_count_at_least(owner, 0xE) == 0) {
                target_out->x = owner->position_38.x;
                target_out->y = owner->position_38.y;
                target_out->z = owner->position_38.z;
            } else if (next == 1) {
                target_out->x = owner->controller_1C8->position_44.x;
                target_out->y = owner->controller_1C8->position_44.y;
                target_out->z = owner->controller_1C8->position_44.z;
            } else {
                Angles angles;

                actor_record_rotation_angles(owner, &angles);
                controller = owner->controller_1C8;
                offset_point(target_out, controller, &angles, (f32)controller->parameters_10->scale_2C * 4.0f);
            }
        }
        if (points_within_xz_distance(&owner->position_38, target_out, owner->speed_164 / 2.0f) == 0) {
            result = next;
        } else {
            result = direction;
        }
    }
    return result;
}

s32 route_actor_probe_allows(Fn800F34B0Owner *owner, u8 direction)
{
    s32 result = 2;

    if (owner != 0 && owner->controller_1C8 != 0) {
        s32 moved;

        try_move(owner, direction, &moved);
        if (moved) {
            result = direction;
        } else if ((f32)(s32)game_rand() * 3.0517578e-05f < 0.5f) {
            Vec3 target;
            s32 next = pick_next(owner, direction, &target);

            try_move(owner, next, &moved);
            if (moved) {
                result = next;
            }
        }
    }
    return result;
}
