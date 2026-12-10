typedef signed short s16;
typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct PositionRecord {
    char pad0[8];
    Vec3f position;
    char pad14[0x20];
} PositionRecord;

typedef struct PositionTable {
    char pad0[0x154];
    PositionRecord *records;
} PositionTable;

typedef struct PositionState {
    char pad0[0x14];
    s16 recordNumber;
    char pad16[6];
    Vec3f offset;
    u32 rotation[3];
    char pad34[0x18];
    PositionTable *table;
} PositionState;

typedef struct PositionObject {
    char pad0[0x24];
    PositionState *state;
} PositionObject;

extern void battle_point_rotate_degrees(Vec3f *input, Vec3f *output, u32 *rotation);

void battle_character_last_node_position(PositionObject *object, Vec3f *position)
{
    PositionState *state = object->state;
    PositionRecord *record =
        &state->table->records[state->recordNumber - 1];

    battle_point_rotate_degrees(&record->position, position, state->rotation);
    position->x += state->offset.x;
    position->y += state->offset.y;
    position->z += state->offset.z;
}
