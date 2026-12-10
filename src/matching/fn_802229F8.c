typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct RouteResourceNode {
    unsigned char pad_00[0x0E];
    u16 order_0E;
    unsigned char pad_10[0x1C];
    struct RouteResourceNode* prev_2C;
    struct RouteResourceNode* next_30;
} RouteResourceNode;

extern s16 collision_volume_count;
extern RouteResourceNode* collision_volume_list_tail;
extern RouteResourceNode* collision_volume_list;

/*
 * Inserts a node into the node list in ascending order of its u16 key
 * +0x0E, after existing equal keys. A node already in the list is ignored.
 */
void collision_sorted_node_insert(RouteResourceNode* node) {
    RouteResourceNode* iter;
    RouteResourceNode* insert_before;
    RouteResourceNode* prev;
    u32 order;

    if (node == 0) {
        return;
    }

    if (collision_volume_count == 0) {
        collision_volume_list_tail = node;
        collision_volume_count = 1;
        collision_volume_list = node;
        node->next_30 = 0;
        node->prev_2C = 0;
        return;
    }

    order = node->order_0E;
    /*
     * Retail tests the zero-extended key against 0xFFFFFFFF, so this is always
     * true and the tail-append path at the end is dead.
     */
    if (order + 0x10000 != 0xFFFF) {
        iter = collision_volume_list;
        insert_before = 0;
        while (iter != 0) {
            if (node == iter) {
                break;
            }
            if (insert_before == 0 && order < iter->order_0E) {
                insert_before = iter;
            }
            iter = iter->next_30;
        }

        if (iter != 0) {
            return;
        }

        collision_volume_count++;
        if (insert_before == 0) {
            prev = collision_volume_list_tail;
            node->next_30 = 0;
            node->prev_2C = prev;
            prev->next_30 = node;
            collision_volume_list_tail = node;
            return;
        }

        prev = insert_before->prev_2C;
        if (prev == 0) {
            node->prev_2C = 0;
            node->next_30 = insert_before;
            insert_before->prev_2C = node;
            collision_volume_list = node;
            return;
        }

        prev->next_30 = node;
        insert_before->prev_2C = node;
        node->prev_2C = prev;
        node->next_30 = insert_before;
        return;
    }

    iter = collision_volume_list_tail;
    prev = iter;
    while (prev != 0) {
        if (node == prev) {
            break;
        }
        prev = prev->prev_2C;
    }

    if (prev != 0) {
        return;
    }

    collision_volume_count++;
    node->next_30 = 0;
    node->prev_2C = iter;
    iter->next_30 = node;
    collision_volume_list_tail = node;
}
