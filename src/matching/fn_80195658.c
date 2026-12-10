typedef unsigned char u8;

typedef struct Fn80195658Node Fn80195658Node;

extern Fn80195658Node *menu_screen_table[];
extern void panel_record_finish_animation(void *resource);

static inline u8 *NodePayload(Fn80195658Node *node)
{
    return *(u8 **)((u8 *)node + 0x24);
}

static inline void ReleaseResources(void)
{
    int i;

    for (i = 0; i < 0x9D; i++) {
        Fn80195658Node *node = menu_screen_table[i + 4];

        if (node != 0) {
            panel_record_finish_animation(NodePayload(node) + 8);
        }
    }
}

void field_menu_release_node_boxes_and_modes(void)
{
    int i;

    ReleaseResources();

    for (i = 0; i < 0x9D; i++) {
        Fn80195658Node *node = menu_screen_table[i + 4];

        if (node != 0) {
            *(void **)NodePayload(node) = 0;
        }
    }
}
