typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn801E9AE0Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn801E9AE0Vec3;

typedef struct Fn801E9AE0Control {
    u8 pad_00[0x10];
    void *data_10;
} Fn801E9AE0Control;

typedef struct Fn801E9AE0Data {
    u8 pad_00[0x24];
    unsigned int field_24;
    unsigned int field_28;
} Fn801E9AE0Data;

typedef struct Fn801E9AE0Child {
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
    Fn801E9AE0Control *control_1c8;
    u8 pad_1cc[0x66];
    u16 index_232;
    u8 pad_234[0x18];
    Fn801E9AE0Vec3 position_24c;
} Fn801E9AE0Child;

typedef struct Fn801E9AE0Object {
    u8 pad_00[0x08];
    void *resource_08;
    u8 pad_0c[0x0c];
    u8 flags_18;
    u8 pad_19[0x0b];
    Fn801E9AE0Child *child_24;
} Fn801E9AE0Object;

typedef struct Fn801E9AE0Global {
    u8 pad_00[0x38];
    f32 x;
    f32 y;
    f32 z;
} Fn801E9AE0Global;

extern Fn801E9AE0Global *player_actor;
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
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Fn801E9AE0Vec3 *vector);
extern void route_object_draw_with_textures(Fn801E9AE0Child *child);

static inline f32 DistanceToReference(Fn801E9AE0Child *first_child)
{
    Fn801E9AE0Vec3 child_position;
    Fn801E9AE0Vec3 global_position;
    Fn801E9AE0Global *global = player_actor;
    global_position.x = global->x;
    global_position.y = global->y;
    global_position.z = global->z;
    child_position.x = first_child->position_24c.x;
    child_position.y = first_child->position_24c.y;
    child_position.z = first_child->position_24c.z;
    return geometry_points_distance(&global_position, &child_position);
}

void field_puzzle_part_face_and_pulse(Fn801E9AE0Object *object)
{
    Fn801E9AE0Child *child;
    s32 rotation[3];
    f32 distance;
    int axis;

    if ((((u8 *)object->resource_08)[0x18] & 0x40) != 0) {
        object->flags_18 |= 0x40;
        return;
    }

    distance = DistanceToReference(object->child_24);

    child = object->child_24;
    angle_pitch_and_yaw_of_vector(rotation, (const Fn801E9AE0Vec3 *)((u8 *)camera_view + 0xc));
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
        if (distance < (f32)((Fn801E9AE0Data *)child->control_1c8->data_10)->field_28) {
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
                    (f32)((Fn801E9AE0Data *)child->control_1c8->data_10)->field_24 ||
                field_puzzle_mode != 0) {
                route_object_draw_with_textures(child);
            }
        }
    }
}
