typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct CollisionState {
    u8 pad_00[0x28];
    s32 field_28;
    s16 field_2C;
    s16 field_2E;
    u16 field_30;
} CollisionState;
typedef struct RouteObject {
    u8 pad_00[0x38];
    Vec3 position_38;
    u8 pad_44[0x88];
    Vec3 direction_CC;
    Vec3 offset_D8;
    u8 pad_E4[0xD4];
    CollisionState *collision_1B8;
} RouteObject;

extern const f32 lbl_80349DE8;
extern const f32 lbl_80349DEC;
extern void rotation_scaled_fixed_vector(Vec3 *, const s32[2], s32, f32);
extern s32 ground_probe_segment(Vec3 *, const Vec3 *, const Vec3 *, CollisionState *);
extern void geometry_three_point_normal(const Vec3 *, const Vec3 *, const Vec3 *, Vec3 *);
extern f32 vector_normalise(Vec3 *);

s32 actor_seat_on_ground_three_point(RouteObject *object, s32 angle, const s32 rotation[3])
{
    Vec3 hits[3];
    Vec3 rotated[3];
    CollisionState collision;
    Vec3 first;
    Vec3 second;
    s32 result;
    f32 dx, dy, dz;
    f32 sx, sy, sz;

    rotation_scaled_fixed_vector(&rotated[0], rotation, angle + 0x2AAA, lbl_80349DEC);
    rotation_scaled_fixed_vector(&rotated[1], rotation, angle - 0x2AAA, lbl_80349DEC);
    rotation_scaled_fixed_vector(&rotated[2], rotation, angle + 0x8000, lbl_80349DEC);
    dx = lbl_80349DE8 * object->offset_D8.x;
    dy = lbl_80349DE8 * object->offset_D8.y;
    dz = lbl_80349DE8 * object->offset_D8.z;
    sx = 8.0f * object->offset_D8.x;
    sy = 8.0f * object->offset_D8.y;
    sz = 8.0f * object->offset_D8.z;
    first.x = dx + (object->position_38.x + rotated[0].x);
    first.y = dy + (object->position_38.y + rotated[0].y);
    first.z = dz + (object->position_38.z + rotated[0].z);
    second.x = first.x - sx;
    second.y = first.y - sy;
    second.z = first.z - sz;
    collision.field_28 = object->collision_1B8->field_28;
    collision.field_2C = object->collision_1B8->field_2C;
    collision.field_2E = object->collision_1B8->field_2E;
    collision.field_30 = object->collision_1B8->field_30;
    result = ground_probe_segment(&hits[0], &first, &second, &collision);
    if (result != 0) {
        first.x = dx + (object->position_38.x + rotated[1].x);
        first.y = dy + (object->position_38.y + rotated[1].y);
        first.z = dz + (object->position_38.z + rotated[1].z);
        second.x = first.x - sx;
        second.y = first.y - sy;
        second.z = first.z - sz;
        collision.field_28 = object->collision_1B8->field_28;
        collision.field_2C = object->collision_1B8->field_2C;
        collision.field_2E = object->collision_1B8->field_2E;
        collision.field_30 = object->collision_1B8->field_30;
        result = ground_probe_segment(&hits[1], &first, &second, &collision);
        if (result != 0) {
            first.x = dx + (object->position_38.x + rotated[2].x);
            first.y = dy + (object->position_38.y + rotated[2].y);
            first.z = dz + (object->position_38.z + rotated[2].z);
            second.x = first.x - sx;
            second.y = first.y - sy;
            second.z = first.z - sz;
            collision.field_28 = object->collision_1B8->field_28;
            collision.field_2C = object->collision_1B8->field_2C;
            collision.field_2E = object->collision_1B8->field_2E;
            collision.field_30 = object->collision_1B8->field_30;
            result = ground_probe_segment(&hits[2], &first, &second, &collision);
            if (result != 0) {
                geometry_three_point_normal(&hits[0], &hits[1], &hits[2], &object->offset_D8);
                vector_normalise(&object->offset_D8);
                first.x = object->position_38.x + dx;
                first.y = object->position_38.y + dy;
                first.z = object->position_38.z + dz;
                second.x = first.x - sx;
                second.y = first.y - sy;
                second.z = first.z - sz;
                return ground_probe_segment(&object->position_38, &first, &second,
                                   object->collision_1B8);
            }
        }
    }
    return 0;
}
