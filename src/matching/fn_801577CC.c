typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ShipMotionChannelRetargetEntry {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} ShipMotionChannelRetargetEntry;

typedef struct ShipMotionChannelRetargetRoot {
    u8 pad_000[0x5F4];
    Vec3 offset_5F4;
} ShipMotionChannelRetargetRoot;

extern ShipMotionChannelRetargetRoot *route_owners[2];

extern void render_matrix_set_identity(f32 (*matrix)[4]);
extern void render_matrix_rotate_yxz(f32 (*matrix)[4], s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(f32 (*matrix)[4], Vec3 *in, Vec3 *out);
extern void direction_to_masked_rotation(s32 rotation[3], Vec3 *vector);

void ship_motion_channel_retarget(u8 *base, s32 channel, s32 reference, s32 slot) {
    ShipMotionChannelRetargetRoot *root;
    s32 i;
    ShipMotionChannelRetargetEntry *entry;
    ShipMotionChannelRetargetEntry *ref;
    s32 *rotation;
    s32 value;
    Vec3 delta;
    Vec3 out;
    f32 matrix[4][4];

    root = route_owners[reference];
    entry = (ShipMotionChannelRetargetEntry *)(base + channel * 0x211A4 + slot * 0x8468);
    ref = (ShipMotionChannelRetargetEntry *)(base + reference * 0x211A4 + slot * 0x8468);
    rotation = (s32 *)(base + channel * 0x211A4 + slot * 0x8468 + 0x5838);

    for (i = 0; i < 0x3AD; i++) {
        render_matrix_set_identity(matrix);
        render_matrix_rotate_yxz(matrix, ref->angle_x, ref->angle_y, ref->angle_z);
        render_matrix_transform_point(matrix, &root->offset_5F4, &out);
        delta.x = (ref->x + out.x) - entry->x;
        delta.y = (ref->y + out.y) - entry->y;
        delta.z = (ref->z + out.z) - entry->z;
        delta.x = -delta.x;
        delta.y = -delta.y;
        delta.z = -delta.z;
        direction_to_masked_rotation(rotation, &delta);
        rotation[0] -= entry->angle_x;
        rotation[1] -= entry->angle_y;
        value = rotation[0] & 0xFFFF;
        if (value >= 0x8000) {
            value = -(0x10000 - value);
        }
        rotation[0] = value;
        value = rotation[1] & 0xFFFF;
        if (value >= 0x8000) {
            value = -(0x10000 - value);
        }
        rotation[1] = value;
        entry++;
        ref++;
        rotation += 3;
    }
}
