typedef unsigned int u32;

typedef struct ResourceOwner {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    void (*callback)(void *);
} ResourceOwner;

extern ResourceOwner *node_render_dispatch;

extern void motion_setup_linked_records(void *arg0, float scale);
extern void motion_walk_tree_linked(void *arg0);
extern void shape_setup_linked_records(void *arg0, float value);
extern void shape_walk_tree_blended(void *arg0);

void shape_draw_tree_blended(void *arg0, void *arg1, void *resource,
                 void (*callback)(void *),
                 float scale)
{
    ResourceOwner *owner = node_render_dispatch;

    motion_setup_linked_records(arg1, scale);
    owner->callback = callback;

    if (resource == 0) {
        motion_walk_tree_linked(arg0);
    } else {
        shape_setup_linked_records(resource, scale);
        shape_walk_tree_blended(arg0);
    }
}
