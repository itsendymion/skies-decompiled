typedef unsigned int u32;
typedef struct RenderNode RenderNode;
struct RenderNode {
    u32 flags;
    u32 *object;
    u32 fields08[9];
    RenderNode *child;
    RenderNode *next;
    u32 field34;
};
typedef struct RenderDispatch {
    u32 fields00[3];
    void (*callback)(void *);
} RenderDispatch;
extern RenderDispatch *node_render_dispatch;
extern void render_matrix_push(void);
extern void render_matrix_pop(void);
extern void motion_apply_node_linked(RenderNode *);
extern void shape_morph_and_step_blended(void *, u32 *);
extern void shape_step_both_past_node(void);
void shape_walk_tree_blended(RenderNode *node)
{
    RenderDispatch *dispatch = node_render_dispatch;
    u32 *object;
    u32 replacement;
    u32 original;
    do {
        render_matrix_push();
        motion_apply_node_linked(node);
        if (!(node->flags & 0x80)) {
            object = node->object;
            if (object && !(node->flags & 8)) {
                shape_morph_and_step_blended(object, &replacement);
                original = *object;
                *object = replacement;
                dispatch->callback(object);
                *object = original;
            } else {
                shape_step_both_past_node();
            }
        } else {
            if (node->object && !(node->flags & 8)) {
                dispatch->callback(node->object);
            }
        }
        if (node->child) {
            shape_walk_tree_blended(node->child);
        }
        render_matrix_pop();
        node = node->next;
    } while (node);
}
