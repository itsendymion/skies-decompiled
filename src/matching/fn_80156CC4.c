typedef float f32;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct ShipActorSampleAnimationIntoDefaults {
    Vec3f extra;
    Vec3f position;
    Vec3i rotation;
} ShipActorSampleAnimationIntoDefaults;

extern ShipActorSampleAnimationIntoDefaults ship_animation_sample_defaults;

extern u32 motion_sample_first_node(void *animation, f32 frame, Vec3f *position,
                       Vec3i *rotation, Vec3f *extra);

void ship_actor_sample_animation_into(void *object, void *transform)
{
    Vec3f extra = ship_animation_sample_defaults.extra;
    Vec3f position = ship_animation_sample_defaults.position;
    Vec3i rotation = ship_animation_sample_defaults.rotation;

    motion_sample_first_node(*(void **)((u8 *)object + 0xE8),
                *(f32 *)((u8 *)object + 0x18C), &position, &rotation,
                &extra);

    *(f32 *)((u8 *)transform + 0x38) = position.x;
    *(f32 *)((u8 *)transform + 0x3C) = position.y;
    *(f32 *)((u8 *)transform + 0x40) = position.z;
    *(s32 *)((u8 *)transform + 0x44) = rotation.x;
    *(s32 *)((u8 *)transform + 0x48) = rotation.y;
    *(s32 *)((u8 *)transform + 0x4C) = rotation.z;
}
