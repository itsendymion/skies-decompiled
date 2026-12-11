typedef unsigned int u32;
typedef float f32;

typedef struct VertexStreamDrawTreeNode {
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
    struct VertexStreamDrawTreeNode *child;
    struct VertexStreamDrawTreeNode *next;
    f32 value;
} VertexStreamDrawTreeNode;

typedef struct VertexStreamDrawTreeCallbackTable {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    void (*callback)(void *);
} VertexStreamDrawTreeCallbackTable;

extern int motion_has_visibility;
extern void *motion_tree_motion;
extern void (*node_draw_hook)(VertexStreamDrawTreeNode *);
extern VertexStreamDrawTreeCallbackTable *node_render_dispatch;
extern void **vertex_stream_active;

extern int render_matrix_push(void);
extern int render_matrix_pop(void);
extern void render_matrix_current_translate(void *arg0);
extern void render_matrix_current_rotate_axis_angle(void *arg0, f32 arg1);
extern void render_matrix_current_rotate_euler(void *arg0, u32 arg1);
extern void render_matrix_current_scale(void *arg0);
extern void motion_apply_node(VertexStreamDrawTreeNode *arg0);
extern void motion_apply_visibility(u32 *flags);
extern void vertex_stream_blend_chunks(void *arg0);
extern void vertex_stream_step(void);

void vertex_stream_draw_tree(VertexStreamDrawTreeNode *node) {
    VertexStreamDrawTreeNode saved;
    void *field_4;
    u32 flags;

    do {
        render_matrix_push();

        if (motion_tree_motion != 0) {
            motion_apply_node(node);
            if (motion_has_visibility != 0) {
                saved = *node;
                motion_apply_visibility(&node->flags);
            }
        } else {
            if (!(node->flags & 1)) {
                render_matrix_current_translate(&node->field_8);
            }

            flags = node->flags;
            if (!(flags & 2)) {
                if (flags & 0x400) {
                    render_matrix_current_rotate_axis_angle(&node->field_14, node->value);
                } else {
                    render_matrix_current_rotate_euler(&node->field_14, flags & 0x20);
                }
            }

            if (!(node->flags & 4)) {
                render_matrix_current_scale(&node->field_20);
            }
        }

        if (node_draw_hook != 0) {
            node_draw_hook(node);
        }

        flags = node->flags;
        if (!(flags & 0x80)) {
            field_4 = node->field_4;
            if (field_4 != 0 && !(flags & 8)) {
                if (**(u32 **)vertex_stream_active != 0) {
                    vertex_stream_blend_chunks(field_4);
                }
                node_render_dispatch->callback(field_4);
            }
            vertex_stream_step();
        } else {
            field_4 = node->field_4;
            if (field_4 != 0 && !(flags & 8)) {
                node_render_dispatch->callback(field_4);
            }
        }

        if (motion_tree_motion != 0 && motion_has_visibility != 0) {
            *node = saved;
        }

        if (node->child != 0) {
            vertex_stream_draw_tree(node->child);
        }

        render_matrix_pop();
        node = node->next;
    } while (node != 0);
}
