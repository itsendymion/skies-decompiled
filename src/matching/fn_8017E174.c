typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TransitionScreenShowState0RecordsNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} TransitionScreenShowState0RecordsNode;

extern TransitionScreenShowState0RecordsNode *menu_screen_table[];
extern u8 menu_page_records[];
extern const float lbl_8034B100;

extern void field_menu_release_node_boxes_and_modes(void);
extern void panel_record_set_dimming(u8 *record, u8 value);
extern void panel_record_set_brightness(float *record, float value);

void transition_screen_show_state0_records(void)
{
    int i;
    u8 *record;

    field_menu_release_node_boxes_and_modes();

    *(u32 *)menu_screen_table[8]->payload_24 = 1;
    *(u32 *)menu_screen_table[*(u32 *)(menu_page_records + 0x1E4) + 0x7C]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x72]->payload_24 = 1;
    *(u32 *)menu_screen_table[0x73]->payload_24 = 1;

    for (i = 0; i < 8; i++) {
        *(u32 *)menu_screen_table[0x7E + i]->payload_24 = 1;
        record = menu_screen_table[0x7E + i]->payload_24 + 8;
        panel_record_set_dimming(record, 1);
        panel_record_set_brightness((float *)record, lbl_8034B100);
    }

    *(u32 *)menu_screen_table[0x64]->payload_24 = 1;
}
