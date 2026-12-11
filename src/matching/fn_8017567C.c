typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ThreeSlotPageShowNodesNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ThreeSlotPageShowNodesNode;

typedef struct ThreeSlotPageShowNodesConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
    u8 pad_80[0xEC];
    u32 index_16C;
} ThreeSlotPageShowNodesConfig;

extern ThreeSlotPageShowNodesNode *menu_screen_table[];
extern u8 menu_page_records[];
extern void field_menu_release_node_boxes_and_modes(void);

void three_slot_page_show_nodes(void)
{
    ThreeSlotPageShowNodesConfig *config = (ThreeSlotPageShowNodesConfig *)menu_page_records;
    int i;

    field_menu_release_node_boxes_and_modes();

    *(u32 *)menu_screen_table[*(u32 *)(menu_page_records + 0x7C) + 4]->payload_24 = 1;
    for (i = 0; i < (s8)*(u8 *)((u8 *)menu_screen_table + 0x0C); i++) {
        *(u32 *)menu_screen_table[i + 4]->payload_24 = 1;
    }

    *(u32 *)menu_screen_table[config->index_16C + 0x23]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x6C]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x6D]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x5E]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x5F]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x60]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x64]->payload_24 = 1;
}
