typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80177D7CNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} Fn80177D7CNode;

typedef struct Fn80177D7CRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn80177D7CRecord;

typedef struct Fn80177D7COwner {
    u8 pad_00[0x24];
    Fn80177D7CRecord **records_24;
} Fn80177D7COwner;

typedef struct Fn80177D7CConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
    u8 pad_80[0xEC];
    u32 index_16C;
} Fn80177D7CConfig;

extern Fn80177D7CNode *menu_screen_table[];
extern Fn80177D7CConfig menu_page_records;
extern Fn80177D7COwner *field_menu_root;

extern void field_menu_release_node_boxes_and_modes(void);

void selection_editor_mark_nodes_ready(void)
{
    Fn80177D7CRecord *state;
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
