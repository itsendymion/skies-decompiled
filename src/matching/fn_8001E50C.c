typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct PivotTransformState {
    char pad0[0x1C];
    Vec3f offset;
    u32 rotation[3];
} PivotTransformState;

typedef struct PivotTransformObject {
    char pad0[0x24];
    PivotTransformState *state;
} PivotTransformObject;

extern void battle_vector_copy(Vec3f *input, Vec3f *output);
extern void battle_point_rotate_degrees(Vec3f *input, Vec3f *output, u32 *rotation);

void battle_object_rotate_about_pivot(Vec3f *input, Vec3f *output,
                 PivotTransformObject *object)
{
    Vec3f relative;
    PivotTransformState *state = object->state;

    battle_vector_copy(input, &relative);
    relative.x -= state->offset.x;
    relative.y -= state->offset.y;
    relative.z -= state->offset.z;

    state = object->state;
    battle_point_rotate_degrees(&relative, output, state->rotation);
    output->x += state->offset.x;
    output->y += state->offset.y;
    output->z += state->offset.z;
}
