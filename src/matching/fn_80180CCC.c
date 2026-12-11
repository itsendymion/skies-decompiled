typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MoonberryScreenShowNodesNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} MoonberryScreenShowNodesNode;

typedef struct MoonberryScreenShowNodesOwner {
    u8 pad_00[0x24];
    u8 *holder_24;
} MoonberryScreenShowNodesOwner;

typedef struct MoonberryScreenShowNodesConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
} MoonberryScreenShowNodesConfig;

typedef struct MoonberryScreenShowNodesState {
    u8 pad_00[0x1C];
    u32 field_1C;
} MoonberryScreenShowNodesState;

extern MoonberryScreenShowNodesNode *menu_screen_table[];
extern MoonberryScreenShowNodesConfig menu_page_records;
extern MoonberryScreenShowNodesOwner *field_menu_root;

extern void field_menu_release_node_boxes_and_modes(void);

void moonberry_screen_show_nodes(void)
{
    int i;
    MoonberryScreenShowNodesState *state;

    state = *(MoonberryScreenShowNodesState **)field_menu_root->holder_24;
    field_menu_release_node_boxes_and_modes();

    *(u32 *)menu_screen_table[menu_page_records.index_7C + 4]->payload_24 = 1;
    for (i = 0; i < (s8)*(u8 *)((u8 *)menu_screen_table + 0x0C); i++) {
        *(u32 *)menu_screen_table[i + 4]->payload_24 = 1;
    }

    *(u32 *)menu_screen_table[0x25]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x6E]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x9F]->payload_24 = 1;
    *(u32 *)menu_screen_table[0xA0]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x4C]->payload_24 = 1;

    for (i = 0; i < 6; i++) {
        if ((state->field_1C & (1u << i)) != 0) {
            *(u32 *)menu_screen_table[0x4D + i]->payload_24 = 1;
        }
    }

    *(u32 *)menu_screen_table[0x64]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x68]->payload_24 = 0;
}
