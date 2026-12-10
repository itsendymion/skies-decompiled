typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;
extern const float lbl_8034B118;

extern void field_menu_release_node_boxes_and_modes(void);
extern void panel_record_set_dimming(u8 *record, u8 value);
extern void panel_record_set_brightness(float *record, float value);

void transition_screen_show_records(void)
{
    int i;
    u8 *state;
    u8 *record;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    field_menu_release_node_boxes_and_modes();

    *(u32 *)(*(u8 **)(menu_screen_table[8] + 0x24)) = 1;
    for (i = 0; i < 2; i++) {
        if ((*(u32 *)(state + 0x0C) & (1 << i)) != 0) {
            *(u32 *)(*(u8 **)(menu_screen_table[0x7C + i] + 0x24)) = 1;
        }
    }

    *(u32 *)(*(u8 **)(menu_screen_table[0x70] + 0x24)) = 1;
    for (i = 0; i < 8; i++) {
        *(u32 *)(*(u8 **)(menu_screen_table[0x7E + i] + 0x24)) = 1;
        record = *(u8 **)(menu_screen_table[0x7E + i] + 0x24) + 8;
        panel_record_set_dimming(record, 0);
        panel_record_set_brightness((float *)record, lbl_8034B118);
    }
}
