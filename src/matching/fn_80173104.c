typedef unsigned char u8;

extern u8 menu_screen_table[];

extern const float lbl_8034ADFC;
extern const float lbl_8034AE00;
extern const float lbl_8034AE04;
extern const float lbl_8034AE08;
extern const float lbl_8034AE10;
extern const float lbl_8034AE14;
extern const float lbl_8034AE18;
extern const float lbl_8034AE1C;
extern const float lbl_8034AE20;
extern const float lbl_8034AE24;
extern const float lbl_8034AE28;

extern void panel_record_set_position(float *arg0, float arg1, float arg2);
extern void panel_record_set_target(float *arg0, float arg1, float arg2);

void card_screen_place_shared_windows(void)
{
    float *record;

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE1C, lbl_8034AE20);
    panel_record_set_position(record, lbl_8034AE1C, lbl_8034AE20);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1E8) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE1C, lbl_8034AE24);
    panel_record_set_position(record, lbl_8034AE1C, lbl_8034AE24);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1EC) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE1C, lbl_8034AE28);
    panel_record_set_position(record, lbl_8034AE1C, lbl_8034AE28);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x224) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE10, lbl_8034ADFC);
    panel_record_set_position(record, lbl_8034AE10, lbl_8034ADFC);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x21C) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE10, lbl_8034AE00);
    panel_record_set_position(record, lbl_8034AE10, lbl_8034AE00);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x228) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE10, lbl_8034AE04);
    panel_record_set_position(record, lbl_8034AE10, lbl_8034AE04);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x220) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE10, lbl_8034AE08);
    panel_record_set_position(record, lbl_8034AE10, lbl_8034AE08);

    record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x190) + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AE14, lbl_8034AE18);
    panel_record_set_position(record, lbl_8034AE14, lbl_8034AE18);
}
