typedef signed short s16;
typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct TransformRecord {
    char pad0[8];
    Vec3f position;
    char pad14[0x20];
} TransformRecord;

typedef struct TransformTable {
    char pad0[0x154];
    TransformRecord *records;
} TransformTable;

typedef struct TransformState {
    char pad0[0x14];
    s16 recordNumber;
    char pad16[6];
    Vec3f offset;
    u32 rotation[3];
    char pad34[0x18];
    TransformTable *table;
} TransformState;

typedef struct TransformObject {
    char pad0[0x24];
    TransformState *state;
} TransformObject;

extern void battle_point_rotate_degrees(Vec3f *input, Vec3f *output, u32 *rotation);

void battle_character_transform_point(Vec3f *input, Vec3f *output, TransformObject *object)
{
    Vec3f recordPosition;
    TransformRecord *record;
    TransformState *state;
    TransformState *initialState = object->state;

    battle_point_rotate_degrees(input, output, initialState->rotation);

    state = object->state;
    record = &state->table->records[state->recordNumber - 1];

    battle_point_rotate_degrees(&record->position, &recordPosition, state->rotation);
    recordPosition.x += state->offset.x;
    recordPosition.y += state->offset.y;
    recordPosition.z += state->offset.z;

    output->x += recordPosition.x;
    output->y += initialState->offset.y;
    output->z += recordPosition.z;
}
