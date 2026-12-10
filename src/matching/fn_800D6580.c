typedef signed short s16;
typedef float f32;

typedef struct Fn800D6580Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn800D6580Vec;

typedef struct Fn800D6580Context {
    char pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} Fn800D6580Context;

typedef struct Fn800D6580Node {
    char pad_00[0x04];
    struct Fn800D6580Node *link_04;
    char pad_08[0x0E];
    s16 rank_16;
    Fn800D6580Vec *position_18;
} Fn800D6580Node;

extern Fn800D6580Context *player_actor;

void route_nodes_order_by_distance(Fn800D6580Node *first, Fn800D6580Node *second)
{
    Fn800D6580Vec *first_position = first->position_18;
    Fn800D6580Context *context = player_actor;
    Fn800D6580Vec *second_position;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 first_distance;
    f32 second_distance;

    dy = first_position->y - context->y_3C;
    dx = first_position->x - context->x_38;
    dz = first_position->z - context->z_40;
    first_distance = dx * dx + dy * dy + dz * dz;

    second_position = second->position_18;
    dy = second_position->y - context->y_3C;
    dx = second_position->x - context->x_38;
    dz = second_position->z - context->z_40;
    second_distance = dx * dx + dy * dy + dz * dz;

    if (first_distance > second_distance) {
        first->rank_16 = 1;
        second->rank_16 = 2;
        first->link_04 = second;
    } else {
        first->rank_16 = 2;
        second->rank_16 = 1;
        second->link_04 = first;
    }
}
