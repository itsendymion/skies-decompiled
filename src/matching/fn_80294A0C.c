typedef unsigned int u32;

typedef struct RenderNode RenderNode;

struct RenderNode {
    u32 flags;
    void *field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    RenderNode *child;
    RenderNode *next;
    u32 field_34;
};

typedef struct RenderDispatch {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    void (*callback)(void *);
} RenderDispatch;

extern int motion_has_visibility;
extern void (*node_draw_hook)(RenderNode *);
extern RenderDispatch *node_render_dispatch;

extern void render_matrix_push(void);
extern void render_matrix_pop(void);
extern void motion_apply_node_linked(RenderNode *);
extern void motion_apply_visibility(u32 *);

void motion_walk_tree_linked(RenderNode *node) {
    RenderNode *node0;
    RenderNode *node1;
    RenderNode *node2;
    RenderNode *node3;
    RenderNode *node4;
    void *field_4;
    RenderNode saved0;
    RenderNode saved1;
    RenderNode saved2;
    RenderNode saved3;
    RenderNode saved4;

    node0 = node;
    do {
        render_matrix_push();
        motion_apply_node_linked(node0);
        if (motion_has_visibility != 0) {
            saved0 = *node0;
            motion_apply_visibility(&node0->flags);
        }
        if (node_draw_hook != 0) {
            node_draw_hook(node0);
        }
        field_4 = node0->field_4;
        if (field_4 != 0 && !(node0->flags & 8)) {
            node_render_dispatch->callback(field_4);
        }
        if (motion_has_visibility != 0) {
            *node0 = saved0;
        }

        node1 = node0->child;
        if (node1 != 0) {
            do {
                render_matrix_push();
                motion_apply_node_linked(node1);
                if (motion_has_visibility != 0) {
                    saved1 = *node1;
                    motion_apply_visibility(&node1->flags);
                }
                if (node_draw_hook != 0) {
                    node_draw_hook(node1);
                }
                field_4 = node1->field_4;
                if (field_4 != 0 && !(node1->flags & 8)) {
                    node_render_dispatch->callback(field_4);
                }
                if (motion_has_visibility != 0) {
                    *node1 = saved1;
                }

                node2 = node1->child;
                if (node2 != 0) {
                    do {
                        render_matrix_push();
                        motion_apply_node_linked(node2);
                        if (motion_has_visibility != 0) {
                            saved2 = *node2;
                            motion_apply_visibility(&node2->flags);
                        }
                        if (node_draw_hook != 0) {
                            node_draw_hook(node2);
                        }
                        field_4 = node2->field_4;
                        if (field_4 != 0 && !(node2->flags & 8)) {
                            node_render_dispatch->callback(field_4);
                        }
                        if (motion_has_visibility != 0) {
                            *node2 = saved2;
                        }

                        node3 = node2->child;
                        if (node3 != 0) {
                            do {
                                render_matrix_push();
                                motion_apply_node_linked(node3);
                                if (motion_has_visibility != 0) {
                                    saved3 = *node3;
                                    motion_apply_visibility(&node3->flags);
                                }
                                if (node_draw_hook != 0) {
                                    node_draw_hook(node3);
                                }
                                field_4 = node3->field_4;
                                if (field_4 != 0 && !(node3->flags & 8)) {
                                    node_render_dispatch->callback(field_4);
                                }
                                if (motion_has_visibility != 0) {
                                    *node3 = saved3;
                                }

                                node4 = node3->child;
                                if (node4 != 0) {
                                    do {
                                        render_matrix_push();
                                        motion_apply_node_linked(node4);
                                        if (motion_has_visibility != 0) {
                                            saved4 = *node4;
                                            motion_apply_visibility(&node4->flags);
                                        }
                                        if (node_draw_hook != 0) {
                                            node_draw_hook(node4);
                                        }
                                        field_4 = node4->field_4;
                                        if (field_4 != 0 && !(node4->flags & 8)) {
                                            node_render_dispatch->callback(field_4);
                                        }
                                        if (motion_has_visibility != 0) {
                                            *node4 = saved4;
                                        }
                                        if (node4->child != 0) {
                                            motion_walk_tree_linked(node4->child);
                                        }
                                        render_matrix_pop();
                                        node4 = node4->next;
                                    } while (node4 != 0);
                                }
                                render_matrix_pop();
                                node3 = node3->next;
                            } while (node3 != 0);
                        }
                        render_matrix_pop();
                        node2 = node2->next;
                    } while (node2 != 0);
                }
                render_matrix_pop();
                node1 = node1->next;
            } while (node1 != 0);
        }
        render_matrix_pop();
        node0 = node0->next;
    } while (node0 != 0);
}
