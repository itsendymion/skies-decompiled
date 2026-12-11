typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipAimRelativeAnglesVec3f {
    f32 x;
    f32 y;
    f32 z;
} ShipAimRelativeAnglesVec3f;

typedef struct ShipAimRelativeAnglesPose {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
    u8 pad_18[0x0C];
} ShipAimRelativeAnglesPose;

typedef f32 Fn80156768Matrix[4][4];

typedef struct ShipAimRelativeAnglesObject {
    u8 pad_000[0x5F4];
    ShipAimRelativeAnglesVec3f offset_5F4;
} ShipAimRelativeAnglesObject;

extern ShipAimRelativeAnglesObject *route_owners[2];
extern const f32 lbl_8034A8F8;

extern void ship_lane_table_sample(ShipAimRelativeAnglesPose *out, s32 index, f32 value);
extern void render_matrix_set_identity(Fn80156768Matrix matrix);
extern void render_matrix_rotate_yxz(Fn80156768Matrix matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Fn80156768Matrix matrix, ShipAimRelativeAnglesVec3f *in, ShipAimRelativeAnglesVec3f *out);
extern s32 direction_to_masked_rotation(s32 rotation[3], ShipAimRelativeAnglesVec3f *vector);

s32 ship_aim_relative_angles(s32 target, s32 index, s32 *yaw_out, s32 *pitch_out, f32 value)
{
    Fn80156768Matrix matrix;
    ShipAimRelativeAnglesPose source;
    ShipAimRelativeAnglesPose destination;
    ShipAimRelativeAnglesVec3f delta;
    s32 rotation[3];
    ShipAimRelativeAnglesVec3f offset;
    ShipAimRelativeAnglesObject *object;
    s32 result;
    s32 difference;

    object = route_owners[index];
    ship_lane_table_sample(&source, index, value);
    render_matrix_set_identity(matrix);
    render_matrix_rotate_yxz(matrix, source.angle_x, source.angle_y, source.angle_z);
    render_matrix_transform_point(matrix, &object->offset_5F4, &offset);
    source.x += offset.x;
    source.y += offset.y;
    source.z += offset.z;
    ship_lane_table_sample(&destination, target, value);
    delta.x = source.x - destination.x;
    delta.y = lbl_8034A8F8;
    delta.z = source.z - destination.z;
    delta.x = -delta.x;
    delta.y = -delta.y;
    delta.z = -delta.z;
    result = direction_to_masked_rotation(rotation, &delta);
    if (yaw_out != 0) {
        difference = (rotation[1] - destination.angle_y) & 0xFFFF;
        if (difference >= 0x8000) {
            difference = -(0x10000 - difference);
        }
        *yaw_out = difference;
    }
    if (pitch_out != 0) {
        difference = (rotation[1] - source.angle_y) & 0xFFFF;
        if (difference >= 0x8000) {
            difference = -(0x10000 - difference);
        }
        *pitch_out = difference;
    }
    return result;
}
