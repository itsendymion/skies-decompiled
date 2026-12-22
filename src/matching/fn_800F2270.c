typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Angles {
    int x, y, z;
} Angles;
typedef struct Parameters {
    u8 pad_00[0x28];
    int kind;
    u32 scale;
} Parameters;
typedef struct Controller {
    u8 pad_00[0x10];
    Parameters *parameters;
    u8 pad_14[0x30];
    Vec3 position;
} Controller;
typedef struct Owner {
    u8 pad_00[0x38];
    Vec3 position;
    u8 pad_44[0x184];
    Controller *controller;
} Owner;
typedef struct Offsets {
    Vec3 first[4];
    Vec3 second[4];
} Offsets;
extern const Offsets route_actor_corner_offsets;
extern const Vec3 route_actor_corner_default;
extern const float lbl_80349A5C;
extern int route_parameter_count_at_least(Owner *, u32);
extern void actor_record_rotation_angles(Owner *, Angles *);
extern void render_matrix_set_identity(void *);
extern void render_matrix_rotate_zyx(void *, int, int, int);
extern void render_matrix_scale(void *, float, float, float);
extern void render_matrix_transform_direction(void *, Vec3 *, Vec3 *);

void route_actor_corner_point(Owner *owner, u8 index, Vec3 *output)
{
    /* Retail reserves 0x40 bytes here. The matrix operations use three rows;
     * retain the fourth row as matching-only stack storage. */
    float matrix[4][4];
    Vec3 offset;
    Angles angles;
    float scale;
    if (owner == 0) {
        return;
    }
    scale = lbl_80349A5C * (float)owner->controller->parameters->scale;
    if (!route_parameter_count_at_least(owner, 14)) {
        output->x = owner->position.x;
        output->y = owner->position.y;
        output->z = owner->position.z;
        return;
    }
    index %= 4;
    switch (owner->controller->parameters->kind) {
    case 5:
    case 6:
        offset = route_actor_corner_offsets.second[index];
        break;
    case 7:
    case 8:
        offset = route_actor_corner_offsets.first[index];
        break;
    default:
        offset = route_actor_corner_default;
        break;
    }
    render_matrix_set_identity(matrix);
    actor_record_rotation_angles(owner, &angles);
    render_matrix_rotate_zyx(matrix, angles.x, angles.y, angles.z);
    render_matrix_scale(matrix, scale, scale, scale);
    render_matrix_transform_direction(matrix, &offset, &offset);
    output->x = owner->controller->position.x + offset.x;
    output->y = owner->controller->position.y + offset.y;
    output->z = owner->controller->position.z + offset.z;
}
