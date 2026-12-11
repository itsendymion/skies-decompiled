typedef signed int s32;
typedef unsigned int u32;

typedef struct CameraKind6UpdateVec3f {
    float x;
    float y;
    float z;
} CameraKind6UpdateVec3f;

typedef struct CameraKind6UpdateObject {
    u32 type_00;
    u32 flags_04;
    u32 owner_08;
    CameraKind6UpdateVec3f position_0C;
    CameraKind6UpdateVec3f rotation_18;
    CameraKind6UpdateVec3f world_position_24;
    CameraKind6UpdateVec3f position_offset_30;
    u32 transform_flags_3C;
    s32 transform_40[3];
    CameraKind6UpdateVec3f transform_output_4C;
    u32 state_58[6];
    s32 angle_x_70;
    u32 state_74[11];
    u32 output_A0[3];
    CameraKind6UpdateVec3f world_offset_AC;
    u32 state_B8[5];
    float rotation_scale_CC;
    u32 state_D0[2];
    s32 angle_offset_D8;
} CameraKind6UpdateObject;

extern void camera_tracked_actor_pose(CameraKind6UpdateVec3f *position, void *rotation);
extern void camera_follower_ease_toward(CameraKind6UpdateVec3f *position,
                        CameraKind6UpdateVec3f *offset);
extern void camera_rotation_from_points(s32 rotation[3],
                        CameraKind6UpdateVec3f *first,
                        CameraKind6UpdateVec3f *second);
extern void rotation_length_vector(CameraKind6UpdateVec3f *output,
                        const s32 rotation[3], float scale);
extern void camera_rotation_from_basis(s32 *transform, CameraKind6UpdateVec3f *position,
                        CameraKind6UpdateVec3f *basis, void *output);

void camera_kind6_update(CameraKind6UpdateObject *object)
{
    CameraKind6UpdateVec3f position;
    s32 rotation[3];

    camera_tracked_actor_pose(&object->position_0C, 0);

    position.x = object->world_offset_AC.x;
    position.y = object->position_0C.y;
    position.z = object->world_offset_AC.z;
    camera_follower_ease_toward(&position, &object->world_offset_AC);

    camera_rotation_from_points(rotation, &object->world_offset_AC,
                &object->position_0C);
    object->transform_40[1] = rotation[1] + object->angle_offset_D8;
    rotation[0] = object->angle_x_70;

    rotation_length_vector(&position, rotation,
                -object->rotation_scale_CC);

    object->world_position_24.x =
        object->world_offset_AC.x + object->position_offset_30.x;
    object->world_position_24.y =
        object->world_offset_AC.y + object->position_offset_30.y;
    object->world_position_24.z =
        object->world_offset_AC.z + object->position_offset_30.z;

    object->transform_output_4C.x =
        object->world_position_24.x + position.x;
    object->transform_output_4C.y =
        object->world_position_24.y + position.y;
    object->transform_output_4C.z =
        object->world_position_24.z + position.z;

    camera_rotation_from_basis(object->transform_40, &object->world_position_24,
                &object->transform_output_4C, object->output_A0);
}
