typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CollisionQuery {
    Vec3f position;
    f32 value;
    s16 status;
    u16 flags;
    u8 tail_14[4];
} CollisionQuery;

typedef struct CollisionObject {
    u8 pad_00[0x18];
    Vec3f *position_18;
} CollisionObject;

extern const f32 lbl_80348B84;
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern s32 ground_heights_below(s32 selector, CollisionQuery *query, s32 count);
extern void collision_list_update_world(CollisionObject *object);
extern CollisionObject *collision_list_find_touching_mask(u16 mask, CollisionObject *excluded);

s32 camera_node_can_stand(Vec3f *position, CollisionObject *object) {
    CollisionQuery query;
    f32 angle_scale;
    f32 offset_x;
    f32 offset_z;
    f32 current_y;
    s32 angle;
    s32 remaining;

    angle_scale = lbl_80348B84;
    current_y = position->y;
    remaining = 2;
    angle = 0;

    do {
        offset_x = angle_scale * angle_cosine_16bit(angle);
        offset_z = angle_scale * angle_sine_16bit(angle);
        query.position.x = position->x + offset_x;
        query.position.y = position->y;
        query.position.z = position->z + offset_z;

        ground_heights_below(0, &query, 1);
        if (query.status == 0 || (query.flags & 0x1800) == 0x1800)
            break;
        if ((query.flags & 0x400) != 0 && current_y > query.value)
            current_y = query.value;
        query.position.x = position->x - offset_x;
        query.position.z = position->z - offset_z;
        ground_heights_below(0, &query, 1);
        if (query.status == 0 || (query.flags & 0x1800) == 0x1800)
            break;
        if ((query.flags & 0x400) != 0 && current_y > query.value)
            current_y = query.value;
        angle += 0x4000;
    } while (--remaining > 0);

    if (remaining != 0) {
        return 0;
    }

    object->position_18->x = position->x;
    object->position_18->y = current_y;
    object->position_18->z = position->z;
    collision_list_update_world(object);
    {
        s32 blocked;
        blocked = (s32)collision_list_find_touching_mask(0x1800, object);
        blocked = (u32)(blocked | -blocked) >> 31;
        if (blocked) {
            return 0;
        }
    }
    position->y = current_y;
    return 1;
}
