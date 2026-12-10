typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];

extern const float lbl_8034B0C8;
extern const float lbl_8034B0DC;
extern const float lbl_8034B0E0;
extern const float lbl_8034B0E4;
extern const float lbl_8034B0E8;
extern const float lbl_8034B0EC;
extern const float lbl_8034B0F0;
extern const float lbl_8034B0F4;
extern const float lbl_8034B0F8;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);
extern void panel_record_reset_to_lower(void *record);

void two_tab_list_place_state0_records(void)
{
    int i;
    u8 *node;
    float *record;
    float value;

    node = menu_screen_table[*(u32 *)(menu_page_records + 0x7C) + 4];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0F0, lbl_8034B0F4);
    panel_record_set_position(record, lbl_8034B0F0, lbl_8034B0F4);

    node = menu_screen_table[*(u32 *)(menu_page_records + 0x1E4) + 0x7C];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0DC, lbl_8034B0F8);
    panel_record_set_position(record, lbl_8034B0DC, lbl_8034B0F8);

    node = menu_screen_table[0x72];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0DC, lbl_8034B0E0);
    panel_record_set_position(record, lbl_8034B0DC, lbl_8034B0E0);

    node = menu_screen_table[0x73];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0DC, lbl_8034B0E4);
    panel_record_set_position(record, lbl_8034B0DC, lbl_8034B0E4);

    for (i = 0; i < 5; i++) {
        node = menu_screen_table[0x7E + i];
        record = (float *)(*(u8 **)(node + 0x24) + 8);
        panel_record_reset_to_lower(record);
        value = (float)(i * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B0C8, value);
        panel_record_set_position(record, lbl_8034B0C8, value);
    }

    for (i = 5; i < 8; i++) {
        node = menu_screen_table[0x7E + i];
        record = (float *)(*(u8 **)(node + 0x24) + 8);
        panel_record_reset_to_lower(record);
        value = (float)((i - 5) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B0C8, value);
        panel_record_set_position(record, lbl_8034B0C8, value);
    }

    node = menu_screen_table[0x64];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0E8, lbl_8034B0EC);
    panel_record_set_position(record, lbl_8034B0E8, lbl_8034B0EC);
}
