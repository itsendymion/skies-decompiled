typedef unsigned int u32;

typedef struct CameraKind5UpdateVec3f {
    float x;
    float y;
    float z;
} CameraKind5UpdateVec3f;

typedef struct CameraKind5UpdateObject {
    u32 type_00;
    u32 flags_04;
    u32 owner_08;
    CameraKind5UpdateVec3f position_0C;
    CameraKind5UpdateVec3f rotation_18;
    CameraKind5UpdateVec3f world_position_24;
    CameraKind5UpdateVec3f position_offset_30;
    u32 transform_flags_3C;
    u32 transform_40[3];
    u32 basis_4C[21];
    u32 output_A0;
} CameraKind5UpdateObject;

extern void camera_tracked_actor_pose(CameraKind5UpdateVec3f *position,
                        CameraKind5UpdateVec3f *rotation);
extern void camera_rotation_from_basis(void *transform, CameraKind5UpdateVec3f *position,
                        void *basis, void *output);

void camera_kind5_update(CameraKind5UpdateObject *object)
{
    camera_tracked_actor_pose(&object->position_0C, 0);

    object->world_position_24.x =
        object->position_0C.x + object->position_offset_30.x;
    object->world_position_24.y =
        object->position_0C.y + object->position_offset_30.y;
    object->world_position_24.z =
        object->position_0C.z + object->position_offset_30.z;

    camera_rotation_from_basis(object->transform_40, &object->world_position_24,
                object->basis_4C, &object->output_A0);
}
