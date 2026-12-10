typedef struct CleanupNode {
    void *word0;
    struct CleanupNode *child;
} CleanupNode;

extern void ship_node_unlink_and_clear(void *obj);
extern void arena_free_list0_clone(void *obj);

/*
 * Destroys a node and the chain below it (child +4), deepest first:
 * each node is unlinked (ship_node_unlink_and_clear) and freed (arena_free_list0_clone). The eight
 * spelled-out levels mirror retail's inlined recursion.
 */
void ship_node_destroy_chain(CleanupNode *obj) {
    CleanupNode *node1;
    CleanupNode *node2;
    CleanupNode *node3;
    CleanupNode *node4;
    CleanupNode *node5;
    CleanupNode *node6;
    CleanupNode *node7;
    CleanupNode *node8;
    CleanupNode *next;

    if (obj != 0) {
        node1 = obj->child;
        if (node1 != 0) {
            if (node1 != 0) {
                node2 = node1->child;
                if (node2 != 0) {
                    if (node2 != 0) {
                        node3 = node2->child;
                        if (node3 != 0) {
                            if (node3 != 0) {
                                node4 = node3->child;
                                if (node4 != 0) {
                                    if (node4 != 0) {
                                        node5 = node4->child;
                                        if (node5 != 0) {
                                            if (node5 != 0) {
                                                node6 = node5->child;
                                                if (node6 != 0) {
                                                    if (node6 != 0) {
                                                        node7 = node6->child;
                                                        if (node7 != 0) {
                                                            if (node7 != 0) {
                                                                node8 = node7->child;
                                                                if (node8 != 0) {
                                                                    if (node8 != 0) {
                                                                        next = node8->child;
                                                                        if (next != 0) {
                                                                            ship_node_destroy_chain(next);
                                                                            node8->child = 0;
                                                                        }
                                                                        ship_node_unlink_and_clear(node8);
                                                                        arena_free_list0_clone(node8);
                                                                    }
                                                                    node7->child = 0;
                                                                }
                                                                ship_node_unlink_and_clear(node7);
                                                                arena_free_list0_clone(node7);
                                                            }
                                                            node6->child = 0;
                                                        }
                                                        ship_node_unlink_and_clear(node6);
                                                        arena_free_list0_clone(node6);
                                                    }
                                                    node5->child = 0;
                                                }
                                                ship_node_unlink_and_clear(node5);
                                                arena_free_list0_clone(node5);
                                            }
                                            node4->child = 0;
                                        }
                                        ship_node_unlink_and_clear(node4);
                                        arena_free_list0_clone(node4);
                                    }
                                    node3->child = 0;
                                }
                                ship_node_unlink_and_clear(node3);
                                arena_free_list0_clone(node3);
                            }
                            node2->child = 0;
                        }
                        ship_node_unlink_and_clear(node2);
                        arena_free_list0_clone(node2);
                    }
                    node1->child = 0;
                }
                ship_node_unlink_and_clear(node1);
                arena_free_list0_clone(node1);
            }
            obj->child = 0;
        }
        ship_node_unlink_and_clear(obj);
        arena_free_list0_clone(obj);
    }
}
