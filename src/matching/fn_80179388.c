typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CommandColumnMarkNodesReadyNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CommandColumnMarkNodesReadyNode;

typedef struct CommandColumnMarkNodesReadyState {
    u8 pad_00[0x1C];
    u32 flags_1C;
} CommandColumnMarkNodesReadyState;

typedef struct CommandColumnMarkNodesReadyOwner {
    u8 pad_00[0x24];
    CommandColumnMarkNodesReadyState **records_24;
} CommandColumnMarkNodesReadyOwner;

typedef struct CommandColumnMarkNodesReadyConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
    u8 pad_80[0xEC];
    u32 index_16C;
} CommandColumnMarkNodesReadyConfig;

extern CommandColumnMarkNodesReadyNode *menu_screen_table[];
extern CommandColumnMarkNodesReadyConfig menu_page_records;
extern CommandColumnMarkNodesReadyOwner *field_menu_root;

extern void field_menu_release_node_boxes_and_modes(void);

void command_column_mark_nodes_ready(void)
{
    CommandColumnMarkNodesReadyConfig *config;
    CommandColumnMarkNodesReadyState *state;
    int i;

    config = &menu_page_records;
    state = field_menu_root->records_24[0];
    field_menu_release_node_boxes_and_modes();

    *(u32 *)menu_screen_table[config->index_7C + 4]->payload_24 = 1;

    for (i = 0; i < *(s8 *)((u8 *)menu_screen_table + 0x0C); i++) {
        *(u32 *)menu_screen_table[i + 4]->payload_24 = 1;
    }

    *(u32 *)menu_screen_table[config->index_16C + 0x23]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x3E]->payload_24 = 1;

    for (i = 0; i < 6; i++) {
        if ((state->flags_1C & (1u << i)) != 0) {
            *(u32 *)menu_screen_table[0x3F + i]->payload_24 = 1;
        }
    }

    *(u32 *)menu_screen_table[0x64]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x66]->payload_24 = 0;
}
