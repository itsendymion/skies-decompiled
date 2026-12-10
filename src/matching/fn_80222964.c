typedef signed short s16;

typedef struct RouteResourceNode {
    unsigned char pad_00[0x2C];
    struct RouteResourceNode* prev_2C;
    struct RouteResourceNode* next_30;
} RouteResourceNode;

extern s16 collision_volume_count;
extern RouteResourceNode* collision_volume_list_tail;
extern RouteResourceNode* collision_volume_list;

/*
 * Removes a node from the doubly linked node list if it is present
 * (head collision_volume_list, tail collision_volume_list_tail, count collision_volume_count). The removed
 * node's own links are left unchanged.
 */
void collision_list_unlink(RouteResourceNode* node) {
    RouteResourceNode* iter;
    RouteResourceNode* prev;
    RouteResourceNode* next;

    if (node == 0) {
        return;
    }

    iter = collision_volume_list;
    while (iter != 0) {
        if (node == iter) {
            break;
        }
        iter = iter->next_30;
    }

    if (iter == 0) {
        return;
    }

    collision_volume_count--;
    next = node->next_30;
    prev = node->prev_2C;

    if (next == 0) {
        if (prev == 0) {
            collision_volume_list_tail = 0;
            collision_volume_list = 0;
            return;
        }

        collision_volume_list_tail = prev;
        prev->next_30 = 0;
        return;
    }

    if (prev != 0) {
        prev->next_30 = next;
        next->prev_2C = prev;
        return;
    }

    collision_volume_list = next;
    next->prev_2C = 0;
}
