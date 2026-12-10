typedef unsigned int u32;

extern void ship_node_unlink(void *obj);

/* Unlinks a node from its owner list and clears its first word. */
void ship_node_unlink_and_clear(void *obj) {
    ship_node_unlink(obj);
    *(u32 *)obj = 0;
}
