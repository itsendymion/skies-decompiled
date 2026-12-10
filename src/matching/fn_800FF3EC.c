typedef signed int s32;
typedef unsigned int u32;

extern s32 field_queued_menu_node_count;
extern unsigned char *field_queued_menu_nodes;
extern void *memcpy(void *destination, const void *source, u32 length);

void field_menu_node_queue(const void *source) {
    if (field_queued_menu_nodes != 0) {
        memcpy(field_queued_menu_nodes + field_queued_menu_node_count * 0xC0, source, 0xC0);
        field_queued_menu_node_count++;
    }
}
