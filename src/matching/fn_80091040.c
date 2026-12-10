typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Follower {
    Vec3 position;
    f32 radius_0C;
    f32 limit_10;
    Vec3 last_14;
} Follower;

extern f32 math_signed_sqrt(double value);
extern const f32 lbl_80348B58;
extern const f32 lbl_80348B78;
extern const f32 lbl_80348B7C;
extern const f32 lbl_80348B80;

#pragma fp_contract on

void camera_follower_ease_toward(Vec3 *target, Follower *follower)
{
    f32 radius = follower->radius_0C;
    f32 limit = follower->limit_10;

    if (lbl_80348B58 >= radius) {
        f32 current;

        current = follower->position.x;
        follower->position.x = current + (target->x - current) / lbl_80348B78;
        current = follower->position.y;
        follower->position.y = current + (target->y - current) / lbl_80348B78;
        current = follower->position.z;
        follower->position.z = current + (target->z - current) / lbl_80348B78;
    } else {
        f32 delta_x;
        f32 delta_y;
        f32 delta_z;
        f32 distance_squared;

        delta_x = target->x - follower->position.x;
        delta_y = target->y - follower->position.y;
        delta_z = target->z - follower->position.z;
        distance_squared = delta_y * delta_y;
        distance_squared = delta_x * delta_x + distance_squared;
        distance_squared = delta_z * delta_z + distance_squared;
        if (radius * radius < distance_squared) {
            f32 distance;
            f32 goal_x;
            f32 goal_y;
            f32 goal_z;
            f32 span;
            f32 remaining;
            f32 rate;

            distance = math_signed_sqrt(distance_squared);
            if (lbl_80348B7C < distance) {
                f32 factor = (distance - radius) / distance;

                goal_x = delta_x * factor + follower->position.x;
                goal_y = delta_y * factor + follower->position.y;
                goal_z = delta_z * factor + follower->position.z;
            } else {
                goal_x = target->x;
                goal_y = target->y;
                goal_z = target->z;
            }
            span = limit - radius;
            remaining = distance - radius;
            if (span < remaining || lbl_80348B7C >= remaining) {
                rate = lbl_80348B80;
            } else {
                rate = span / remaining;
            }
            follower->position.x += (goal_x - follower->position.x) / rate;
            follower->position.y += (goal_y - follower->position.y) / rate;
            follower->position.z += (goal_z - follower->position.z) / rate;
        }
    }

    follower->last_14.x = target->x;
    follower->last_14.y = target->y;
    follower->last_14.z = target->z;
}

#pragma fp_contract reset
