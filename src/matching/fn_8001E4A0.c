typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct TransformState {
    char pad0[0x1C];
    Vec3f offset;
    u32 rotation[3];
} TransformState;

typedef struct TransformObject {
    char pad0[0x24];
    TransformState *state;
} TransformObject;

extern void battle_point_rotate_degrees(Vec3f *input, Vec3f *output, u32 *rotation);

void battle_object_local_to_world(Vec3f *input, Vec3f *output, TransformObject *object)
{
    TransformState *state = object->state;

    battle_point_rotate_degrees(input, output, state->rotation);
    output->x += state->offset.x;
    output->y += state->offset.y;
    output->z += state->offset.z;
}
