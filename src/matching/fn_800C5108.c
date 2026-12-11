typedef unsigned int u32;

typedef struct CameraKind3UpdateVec3f {
    float x;
    float y;
    float z;
} CameraKind3UpdateVec3f;

typedef struct CameraKind3UpdateObject {
    u32 type_00;
    u32 flags_04;
    u32 owner_08;
    CameraKind3UpdateVec3f position_0C;
    CameraKind3UpdateVec3f rotation_18;
    CameraKind3UpdateVec3f world_position_24;
    CameraKind3UpdateVec3f position_offset_30;
    u32 transform_flags_3C;
    CameraKind3UpdateVec3f transform_input_40;
    CameraKind3UpdateVec3f transform_output_4C;
    CameraKind3UpdateVec3f camera_offset_58;
    u32 state_64[15];
    CameraKind3UpdateVec3f transform_result_A0;
    CameraKind3UpdateVec3f world_offset_AC;
} CameraKind3UpdateObject;

extern void camera_tracked_actor_pose(CameraKind3UpdateVec3f *position, void *rotation);
extern void camera_follower_ease_toward(CameraKind3UpdateVec3f *position, CameraKind3UpdateVec3f *offset);
extern void camera_rotation_from_basis(void *transform, CameraKind3UpdateVec3f *position,
                        void *basis, void *output);

void camera_kind3_update(CameraKind3UpdateObject *object)
{
    camera_tracked_actor_pose(&object->position_0C, 0);
    camera_follower_ease_toward(&object->position_0C, &object->world_offset_AC);

    object->transform_output_4C.x =
        object->world_offset_AC.x + object->camera_offset_58.x;
    object->transform_output_4C.y =
        object->world_offset_AC.y + object->camera_offset_58.y;
    object->transform_output_4C.z =
        object->world_offset_AC.z + object->camera_offset_58.z;

    object->world_position_24.x =
        object->world_offset_AC.x + object->position_offset_30.x;
    object->world_position_24.y =
        object->world_offset_AC.y + object->position_offset_30.y;
    object->world_position_24.z =
        object->world_offset_AC.z + object->position_offset_30.z;

    camera_rotation_from_basis(&object->transform_input_40, &object->world_position_24,
                &object->transform_output_4C, &object->transform_result_A0);
}
