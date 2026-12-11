typedef signed short s16;
typedef float f32;

typedef struct RouteNodesOrderByDistanceVec {
    f32 x;
    f32 y;
    f32 z;
} RouteNodesOrderByDistanceVec;

typedef struct RouteNodesOrderByDistanceContext {
    char pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} RouteNodesOrderByDistanceContext;

typedef struct RouteNodesOrderByDistanceNode {
    char pad_00[0x04];
    struct RouteNodesOrderByDistanceNode *link_04;
    char pad_08[0x0E];
    s16 rank_16;
    RouteNodesOrderByDistanceVec *position_18;
} RouteNodesOrderByDistanceNode;

extern RouteNodesOrderByDistanceContext *player_actor;

void route_nodes_order_by_distance(RouteNodesOrderByDistanceNode *first, RouteNodesOrderByDistanceNode *second)
{
    RouteNodesOrderByDistanceVec *first_position = first->position_18;
    RouteNodesOrderByDistanceContext *context = player_actor;
    RouteNodesOrderByDistanceVec *second_position;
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
