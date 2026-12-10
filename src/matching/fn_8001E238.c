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
extern void battle_camera_copy_eye(Vec3f *output);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);
extern void position_offset_along_angles(Vec3f *output, Vec3f *position, float scale,
                        void *angles);

void battle_character_aim_at_last_node(Vec3f *arg0, Vec3f *arg1, PositionObject *arg2)
{
    Vec3f position;
    Vec3f output;
    Vec3f angles;
    PositionState *state = arg2->state;
    PositionRecord *record =
        &state->table->records[state->recordNumber - 1];

    battle_point_rotate_degrees(&record->position, &position, state->rotation);
    position.x += state->offset.x;
    position.y += state->offset.y;
    position.z += state->offset.z;
    position.y += arg0->y;
    battle_camera_copy_eye(&output);
    direction_angles_from_a_to_b(&angles, &output, &position);
    position_offset_along_angles(arg1, &position, arg0->x, &angles);
}
