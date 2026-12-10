typedef unsigned char u8;

typedef struct Fn80195960Node Fn80195960Node;

extern Fn80195960Node *menu_screen_table[];
extern int panel_record_is_animating(void *payload);

static inline void *NodePayload(Fn80195960Node *node)
{
    return *(void **)((u8 *)node + 0x24);
}

int field_menu_any_node_box_busy(void)
{
    int index;

    for (index = 0; index < 157; index++) {
        Fn80195960Node *node = menu_screen_table[index + 4];

        if (node != 0 &&
            panel_record_is_animating((u8 *)NodePayload(node) + 8) == 1) {
            return 1;
        }
    }
    return 0;
}
