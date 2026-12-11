typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraReferenceDistanceSquaredGlobals {
    char pad_00[0x10];
    f32 x;
    f32 y;
    f32 z;
} CameraReferenceDistanceSquaredGlobals;

extern CameraReferenceDistanceSquaredGlobals live_camera;

extern void camera_actor_pose(void *arg0, Vec3f *position, Vec3f *rotation);
extern void rotation_turn_fixed_pair_reversed(Vec3f *out0, Vec3f *out1, Vec3f *rotation);

#pragma fp_contract on
/* Squared distance from the reference position (live_camera + 0x10) to
   the object's position advanced by t along its second basis vector. */
f32 camera_reference_distance_squared(void *arg0, f32 t) {
    Vec3f position;
    Vec3f rotation;
    Vec3f diff;
    Vec3f delta;
    f32 y;
    f32 x;
    f32 z;
    f32 y2;
    f32 x2;
    f32 z2;

    camera_actor_pose(arg0, &position, &rotation);
    rotation_turn_fixed_pair_reversed(&diff, &delta, &rotation);

    x = live_camera.x - ((delta.x * t) + position.x);
    y = live_camera.y - ((delta.y * t) + position.y);
    z = live_camera.z - ((delta.z * t) + position.z);
    /* Overwrites rotation_turn_fixed_pair_reversed's unused first output. */
    diff.x = x;
    diff.y = y;
    diff.z = z;
    x2 = x * x;
    y2 = y * y;
    z2 = z * z;
    return (x2 + y2) + z2;
}
#pragma fp_contract reset
