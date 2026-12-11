typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct PartyStatusSwitchNodesOnGlobal {
    u8 pad_00[0x10];
    u8 *entries[0x100];
} PartyStatusSwitchNodesOnGlobal;

extern PartyStatusSwitchNodesOnGlobal menu_screen_table;
extern void field_menu_release_node_boxes_and_modes(void);
extern int field_menu_ship_target_available(void);
extern int party_status_always_true(void);

void party_status_switch_nodes_on(void)
{
    int i;
    int j;
    u8 *payload;

    field_menu_release_node_boxes_and_modes();
    for (i = 0; i < *(s8 *)((u8 *)&menu_screen_table + 0x0C); i++) {
        payload = *(u8 **)(menu_screen_table.entries[i] + 0x24);
        *(u32 *)payload = 1;
        for (j = 0; j < 5; j++) {
            *(u32 *)(*(u8 **)(menu_screen_table.entries[6 + i * 5 + j] + 0x24)) = 1;
        }
    }
    if (field_menu_ship_target_available() != 0) {
        *(u32 *)(*(u8 **)(menu_screen_table.entries[4] + 0x24)) = 1;
        *(u32 *)(*(u8 **)(menu_screen_table.entries[0x6C] + 0x24)) = 1;
        *(u32 *)(*(u8 **)(menu_screen_table.entries[0x6D] + 0x24)) = 1;
    }
    if (party_status_always_true() == 1) {
        payload = *(u8 **)(menu_screen_table.entries[5] + 0x24);
        *(u32 *)payload = 1;
    }
}
