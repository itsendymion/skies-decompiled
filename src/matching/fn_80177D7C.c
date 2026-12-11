typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionEditorMarkNodesReadyNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} SelectionEditorMarkNodesReadyNode;

typedef struct SelectionEditorMarkNodesReadyRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
} SelectionEditorMarkNodesReadyRecord;

typedef struct SelectionEditorMarkNodesReadyOwner {
    u8 pad_00[0x24];
    SelectionEditorMarkNodesReadyRecord **records_24;
} SelectionEditorMarkNodesReadyOwner;

typedef struct SelectionEditorMarkNodesReadyConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
    u8 pad_80[0xEC];
    u32 index_16C;
} SelectionEditorMarkNodesReadyConfig;

extern SelectionEditorMarkNodesReadyNode *menu_screen_table[];
extern SelectionEditorMarkNodesReadyConfig menu_page_records;
extern SelectionEditorMarkNodesReadyOwner *field_menu_root;

extern void field_menu_release_node_boxes_and_modes(void);

void selection_editor_mark_nodes_ready(void)
{
    SelectionEditorMarkNodesReadyRecord *state;
    int i;

    state = field_menu_root->records_24[0];
    field_menu_release_node_boxes_and_modes();

    *(u32 *)menu_screen_table[menu_page_records.index_7C + 4]->payload_24 = 1;
    *(u32 *)menu_screen_table[menu_page_records.index_16C + 0x23]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x37]->payload_24 = 1;

    for (i = 0; i < 6; i++) {
        if ((state->flags_1C & (1u << i)) != 0) {
            *(u32 *)menu_screen_table[0x38 + i]->payload_24 = 1;
        }
    }

    *(u32 *)menu_screen_table[0x64]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x65]->payload_24 = 0;
}
