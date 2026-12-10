typedef unsigned int u32;

typedef struct Vec3f800C5108 {
    float x;
    float y;
    float z;
} Vec3f800C5108;

typedef struct Fn800C5108Object {
    u32 type_00;
    u32 flags_04;
    u32 owner_08;
    Vec3f800C5108 position_0C;
    Vec3f800C5108 rotation_18;
    Vec3f800C5108 world_position_24;
    Vec3f800C5108 position_offset_30;
    u32 transform_flags_3C;
    Vec3f800C5108 transform_input_40;
    Vec3f800C5108 transform_output_4C;
    Vec3f800C5108 camera_offset_58;
    u32 state_64[15];
    Vec3f800C5108 transform_result_A0;
    Vec3f800C5108 world_offset_AC;
} Fn800C5108Object;

extern void camera_tracked_actor_pose(Vec3f800C5108 *position, void *rotation);
extern void camera_follower_ease_toward(Vec3f800C5108 *position, Vec3f800C5108 *offset);
extern void camera_rotation_from_basis(void *transform, Vec3f800C5108 *position,
                        void *basis, void *output);

void camera_kind3_update(Fn800C5108Object *object)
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
