typedef signed short s16;
typedef signed int s32;

typedef struct RouteMatchNode RouteMatchNode;

struct RouteMatchNode {
    s32 type_00;
    unsigned char pad_04[0x08];
    s16 count_0C;
    unsigned char pad_0E[0x02];
    void *resource_10;
    unsigned char pad_14[0xB0];
};

typedef struct RouteMatchRoot {
    s32 type_00;
    unsigned char pad_04[0x08];
    s16 count_0C;
    unsigned char pad_0E[0x02];
    void *resource_10;
    unsigned char pad_14[0x20];
    RouteMatchNode entries_34[1];
} RouteMatchRoot;

typedef struct RouteMatchContext {
    unsigned char pad_00[0x0C];
    s32 active_type_0C;
    RouteMatchNode *left_node_10;
    void *left_resource_14;
    s32 helper_type_18;
    RouteMatchNode *right_node_1C;
    void *right_resource_20;
} RouteMatchContext;

extern RouteMatchContext collision_match_context;
extern RouteMatchNode *collision_shape_test_capsule(void *left, RouteMatchNode *right);
extern RouteMatchNode *collision_shape_test_sphere(void *left, RouteMatchNode *right);
extern RouteMatchNode *collision_shape_test_box(void *left, RouteMatchNode *right);

s32 collision_lists_touch(RouteMatchRoot *left, RouteMatchRoot *right) {
    RouteMatchNode *left_node;
    s32 left_index;

    left_node = left->entries_34;
    left_index = 0;
    collision_match_context.left_resource_14 = left->resource_10;
    collision_match_context.right_resource_20 = right->resource_10;

    while (left_index < left->count_0C) {
        RouteMatchNode *right_node;
        RouteMatchNode *next_right_node;
        s32 right_index;

        collision_match_context.left_node_10 = left_node;
        for (right_node = right->entries_34, right_index = 0;
             right_index < right->count_0C;
             ) {
            collision_match_context.right_node_1C = right_node;
            next_right_node = right_node;

            switch (left_node->type_00) {
            case 0:
                next_right_node = collision_shape_test_box((char *)left_node + 0x64, right_node);
                collision_match_context.active_type_0C = 0;
                break;
            case 1:
                next_right_node = collision_shape_test_sphere((char *)left_node + 0x14, right_node);
                collision_match_context.active_type_0C = 1;
                break;
            case 2:
                next_right_node = collision_shape_test_capsule((char *)left_node + 0x20, right_node);
                collision_match_context.active_type_0C = 2;
                break;
            }

            right_node = next_right_node;
            if (next_right_node == 0) {
                return 1;
            }
            right_index++;
        }

        {
        RouteMatchNode *next_left_node = left_node;

        switch (left_node->type_00) {
        case 0:
            next_left_node = (RouteMatchNode *)((char *)left_node + 0xC4);
            break;
        case 1:
            next_left_node = (RouteMatchNode *)((char *)left_node + 0x24);
            break;
        case 2:
            next_left_node = (RouteMatchNode *)((char *)left_node + 0x3C);
            break;
        }
        left_node = next_left_node;
        }
        left_index++;
    }

    return 0;
}
