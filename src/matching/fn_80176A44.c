typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionScreenMarkNodesReadyPayload {
    u32 *field_24;
} SelectionScreenMarkNodesReadyPayload;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;

extern void field_menu_release_node_boxes_and_modes(void);

static inline SelectionScreenMarkNodesReadyPayload *Fn80176A44PayloadAt(u8 *node)
{
    return (SelectionScreenMarkNodesReadyPayload *)(node + 0x24);
}

void selection_screen_mark_nodes_ready(void)
{
    u8 *state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    u8 **table;
    u32 table_index;

    field_menu_release_node_boxes_and_modes();

    table = &menu_screen_table[4];
    Fn80176A44PayloadAt(table[*(u32 *)(menu_page_records + 0x7C)])
        ->field_24[0] = 1;
    Fn80176A44PayloadAt(
        menu_screen_table[*(u32 *)(menu_page_records + 0x16C) + 0x23])
        ->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x6C])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x6D])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x63])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x61])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x62])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x45])->field_24[0] = 1;
    table_index = *(u32 *)(menu_page_records + 0x3C4);
    table_index += 0x43;
    Fn80176A44PayloadAt(table[table_index])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x64])->field_24[0] = 1;
    Fn80176A44PayloadAt(menu_screen_table[0x67])->field_24[0] = 0;
    *(u32 *)(state + 0x6C) = 1;
}
