typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldPuzzlePartFaceAndPulseVec3 {
    f32 x;
    f32 y;
    f32 z;
} FieldPuzzlePartFaceAndPulseVec3;

typedef struct FieldPuzzlePartFaceAndPulseControl {
    u8 pad_00[0x10];
    void *data_10;
} FieldPuzzlePartFaceAndPulseControl;

typedef struct FieldPuzzlePartFaceAndPulseData {
    u8 pad_00[0x24];
    unsigned int field_24;
    unsigned int field_28;
} FieldPuzzlePartFaceAndPulseData;

typedef struct FieldPuzzlePartFaceAndPulseChild {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03c;
    f32 field_040;
    s32 field_044;
    s32 field_048;
    s32 field_04c;
    f32 scale[3];
    u8 pad_05c[0x10c];
    s16 field_168;
    u8 pad_16a[0x1a];
    s32 field_184;
    u8 pad_188[0x40];
    FieldPuzzlePartFaceAndPulseControl *control_1c8;
    u8 pad_1cc[0x66];
    u16 index_232;
    u8 pad_234[0x18];
    FieldPuzzlePartFaceAndPulseVec3 position_24c;
} FieldPuzzlePartFaceAndPulseChild;

typedef struct FieldPuzzlePartFaceAndPulseObject {
    u8 pad_00[0x08];
    void *resource_08;
    u8 pad_0c[0x0c];
    u8 flags_18;
    u8 pad_19[0x0b];
    FieldPuzzlePartFaceAndPulseChild *child_24;
} FieldPuzzlePartFaceAndPulseObject;

typedef struct FieldPuzzlePartFaceAndPulseGlobal {
    u8 pad_00[0x38];
    f32 x;
    f32 y;
    f32 z;
} FieldPuzzlePartFaceAndPulseGlobal;

extern FieldPuzzlePartFaceAndPulseGlobal *player_actor;
extern f32 camera_view[];
extern f32 field_puzzle_positions[];
extern f32 field_puzzle_slots[];
extern const f32 lbl_8034C028;
extern const f32 lbl_8034C050;
extern const f32 lbl_8034C054;
extern s32 field_puzzle_mode;
extern s32 field_puzzle_alert_state;
extern s32 field_puzzle_marker_grown;

extern f32 geometry_points_distance(const void *first, const void *second);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const FieldPuzzlePartFaceAndPulseVec3 *vector);
extern void route_object_draw_with_textures(FieldPuzzlePartFaceAndPulseChild *child);

static inline f32 DistanceToReference(FieldPuzzlePartFaceAndPulseChild *first_child)
{
    FieldPuzzlePartFaceAndPulseVec3 child_position;
    FieldPuzzlePartFaceAndPulseVec3 global_position;
    FieldPuzzlePartFaceAndPulseGlobal *global = player_actor;
    global_position.x = global->x;
    global_position.y = global->y;
    global_position.z = global->z;
    child_position.x = first_child->position_24c.x;
    child_position.y = first_child->position_24c.y;
    child_position.z = first_child->position_24c.z;
    return geometry_points_distance(&global_position, &child_position);
}

void field_puzzle_part_face_and_pulse(FieldPuzzlePartFaceAndPulseObject *object)
{
    FieldPuzzlePartFaceAndPulseChild *child;
    s32 rotation[3];
    f32 distance;
    int axis;

    if ((((u8 *)object->resource_08)[0x18] & 0x40) != 0) {
        object->flags_18 |= 0x40;
        return;
    }

    distance = DistanceToReference(object->child_24);

    child = object->child_24;
    angle_pitch_and_yaw_of_vector(rotation, (const FieldPuzzlePartFaceAndPulseVec3 *)((u8 *)camera_view + 0xc));
    child->field_044 = rotation[0] - 0x4000;
    child->field_048 = rotation[1];
    child->field_04c = rotation[2];
    child->field_03c =
        field_puzzle_slots[child->index_232 * 3 + 1] + field_puzzle_positions[child->index_232 * 3 + 1];
    child->field_038 =
        field_puzzle_slots[child->index_232 * 3] + field_puzzle_positions[child->index_232 * 3];
    child->field_040 =
        field_puzzle_slots[child->index_232 * 3 + 2] + field_puzzle_positions[child->index_232 * 3 + 2];

    if (child->field_168 == 0) {
        for (axis = 0; axis < 3; axis++) {
            child->scale[axis] += lbl_8034C050;
            if (field_puzzle_alert_state)
                child->scale[axis] += lbl_8034C050;
            if (child->scale[axis] >= lbl_8034C054) {
                child->field_168 = 1;
                child->scale[axis] = lbl_8034C054;
            }
        }
    } else {
        for (axis = 0; axis < 3; axis++) {
            child->scale[axis] -= lbl_8034C050;
            if (field_puzzle_alert_state)
                child->scale[axis] -= lbl_8034C050;
            if (child->scale[axis] <= lbl_8034C028) {
                child->field_168 = 0;
                child->scale[axis] = lbl_8034C028;
            }
        }
    }

    if (field_puzzle_marker_grown == 1) {
        child->field_184 = 1;
        if (distance < (f32)((FieldPuzzlePartFaceAndPulseData *)child->control_1c8->data_10)->field_28) {
            object->flags_18 |= 0x40;
            return;
        }
        return;
    } else {

        child->field_184 = 0;
        if (field_puzzle_alert_state == 0) {
            route_object_draw_with_textures(child);
        } else {
            if (DistanceToReference(child) <
                    (f32)((FieldPuzzlePartFaceAndPulseData *)child->control_1c8->data_10)->field_24 ||
                field_puzzle_mode != 0) {
                route_object_draw_with_textures(child);
            }
        }
    }
}
