typedef unsigned int u32;

typedef struct Vec3f800C4B18 {
    float x;
    float y;
    float z;
} Vec3f800C4B18;

typedef struct Fn800C4B18Object {
    u32 type_00;
    u32 flags_04;
    u32 owner_08;
    Vec3f800C4B18 position_0C;
    Vec3f800C4B18 rotation_18;
    Vec3f800C4B18 world_position_24;
    Vec3f800C4B18 position_offset_30;
    u32 transform_flags_3C;
    u32 transform_40[3];
    u32 basis_4C[21];
    u32 output_A0;
} Fn800C4B18Object;

extern void camera_tracked_actor_pose(Vec3f800C4B18 *position,
                        Vec3f800C4B18 *rotation);
extern void camera_rotation_from_basis(void *transform, Vec3f800C4B18 *position,
                        void *basis, void *output);

void camera_kind5_update(Fn800C4B18Object *object)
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
