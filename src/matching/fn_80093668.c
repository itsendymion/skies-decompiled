typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CollisionResource CollisionResource;

struct CollisionResource {
    u8 pad_00[0x18];
    Vec3f *position_18;
};

typedef struct CollisionSample {
    Vec3f first;
    u8 pad_0C[0x18];
    Vec3f second;
    u8 pad_30[0x18];
} CollisionSample;

typedef struct CameraSteerAroundObjectsObject {
    u8 pad_00[0xF0];
    Vec3f position_f0;
    u8 pad_FC[0x2C];
    CollisionResource *resource_128;
    u8 pad_12C[0x9C];
    CollisionSample samples_1C8[2];
} CameraSteerAroundObjectsObject;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348B84;
extern const f32 lbl_80348B9C;
extern u8 collision_match_context[];

extern void matrix_transform_point(Vec3f *destination, const Vec3f *source, s32 transform);
extern f32 vector_normalise(Vec3f *vector);
extern s32 angle_yaw_of_xz(f32 x, f32 z);
extern void collision_list_update_world(CollisionResource *resource);
extern CollisionResource *collision_list_find_touching_mask(u16 mask, CollisionResource *excluded);
extern void volume_push_out(Vec3f *out, void *left, void *right);

typedef struct CollisionContext {
    u8 pad_00[0x10];
    void *left_10;
    u8 pad_14[0x8];
    void *right_1C;
} CollisionContext;

#define COLLISION_CONTEXT ((CollisionContext *)collision_match_context)

#pragma fp_contract on
static inline s32 abs_angle(s32 angle)
{
    if (angle < 0) {
        angle = -angle;
    }
    return angle;
}

static inline int collides(CollisionResource *resource)
{
    u32 hit = (u32)collision_list_find_touching_mask(0x1800, resource);

    return (hit | -hit) >> 31;
}

s32 camera_steer_around_objects(s32 unused, s32 transform, const Vec3f *point, CameraSteerAroundObjectsObject *object)
{
    s32 index;
    Vec3f delta;
    Vec3f side;
    Vec3f adjustment;
    f32 target_x;
    f32 target_y;
    f32 target_z;
    s32 best_angle;
    s32 best_distance;
    CollisionSample *sample;
    CollisionResource *resource;

    target_x = point->x;
    delta.x = target_x - object->position_f0.x;
    target_y = point->y;
    delta.y = target_y - object->position_f0.y;
    target_z = point->z;
    delta.z = target_z - object->position_f0.z;
    if (transform != 0) {
        matrix_transform_point(&delta, &delta, transform);
        target_x = delta.x + object->position_f0.x;
        target_y = delta.y + object->position_f0.y;
        target_z = delta.z + object->position_f0.z;
    }

    delta.y = lbl_80348B58;
    vector_normalise(&delta);
    delta.x *= lbl_80348B84;
    delta.z *= lbl_80348B84;
    matrix_transform_point(&side, &delta, 0x4000);
    delta.x *= lbl_80348B9C;
    delta.z *= lbl_80348B9C;

    sample = object->samples_1C8;
    resource = object->resource_128;
    index = 2;
    best_distance = 0;
    best_angle = 0;
    resource->position_18->y = target_y;
    do {
        sample->first.x = target_x + side.x;
        sample->first.z = target_z + side.z;
        sample->second.x = target_x - side.x;
        sample->second.z = target_z - side.z;
        resource->position_18->x = sample->first.x;
        resource->position_18->z = sample->first.z;
        collision_list_update_world(resource);
        if (collides(resource)) {
            s32 angle0;
            s32 angle1;
            s32 distance;
            f32 offset_z;
            f32 offset_x;

            offset_x = object->position_f0.x - resource->position_18->x;
            offset_z = object->position_f0.z - resource->position_18->z;
            angle0 = angle_yaw_of_xz(offset_x, offset_z);
            volume_push_out(&adjustment, COLLISION_CONTEXT->left_10, COLLISION_CONTEXT->right_1C);
            offset_x -= adjustment.x;
            offset_z -= adjustment.z;
            angle1 = angle_yaw_of_xz(offset_x, offset_z);
            angle1 = (s32)(u16)(angle1 + (0x8000 - (u16)angle0)) - 0x8000;
            distance = abs_angle(angle1);
            if (best_distance < distance) {
                best_angle = angle1;
                best_distance = distance;
            }
        }

        resource->position_18->x = sample->second.x;
        resource->position_18->z = sample->second.z;
        collision_list_update_world(resource);
        if (collides(resource)) {
            s32 angle0;
            s32 angle1;
            s32 distance;
            f32 offset_z;
            f32 offset_x;

            offset_x = object->position_f0.x - resource->position_18->x;
            offset_z = object->position_f0.z - resource->position_18->z;
            angle0 = angle_yaw_of_xz(offset_x, offset_z);
            volume_push_out(&adjustment, COLLISION_CONTEXT->left_10, COLLISION_CONTEXT->right_1C);
            offset_x -= adjustment.x;
            offset_z -= adjustment.z;
            angle1 = angle_yaw_of_xz(offset_x, offset_z);
            angle1 = (s32)(u16)(angle1 + (0x8000 - (u16)angle0)) - 0x8000;
            distance = abs_angle(angle1);
            if (best_distance < distance) {
                best_angle = angle1;
                best_distance = distance;
            }
        }

        target_x += delta.x;
        target_z += delta.z;
        sample++;
    } while (--index > 0);

    transform += best_angle;
    return transform;
}
#pragma fp_contract reset
