typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];

extern const float lbl_8034B0C8;
extern const float lbl_8034B0F0;
extern const float lbl_8034B0F4;
extern const float lbl_8034B0F8;
extern const float lbl_8034B0DC;
extern const float lbl_8034B0E0;
extern const float lbl_8034B0E4;
extern const float lbl_8034B0E8;
extern const float lbl_8034B0EC;
extern const double lbl_8034B0D0;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);
extern void panel_record_reset_to_lower(void *record);

void two_tab_list_place_records(void)
{
    int i;
    u32 index;
    float *record;
    float value;

    index = *(u32 *)(menu_page_records + 0x7C);
    record = (float *)(*(u8 **)(menu_screen_table[index + 4] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0F0, lbl_8034B0F4);
    panel_record_set_position(record, lbl_8034B0F0, lbl_8034B0F4);

    index = *(u32 *)(menu_page_records + 0x1E4);
    record = (float *)(*(u8 **)(menu_screen_table[index + 0x7C] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0F0, lbl_8034B0F8);
    panel_record_set_position(record, lbl_8034B0F0, lbl_8034B0F8);

    record = (float *)(*(u8 **)(menu_screen_table[0x72] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0DC, lbl_8034B0E0);
    panel_record_set_position(record, lbl_8034B0DC, lbl_8034B0E0);

    record = (float *)(*(u8 **)(menu_screen_table[0x73] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0DC, lbl_8034B0E4);
    panel_record_set_position(record, lbl_8034B0DC, lbl_8034B0E4);

    for (i = 0; i < 5; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x7E + i] + 0x24) + 8);
        panel_record_reset_to_lower(record);
        value = (float)(i * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B0C8, value);
        panel_record_set_position(record, lbl_8034B0C8, value);
    }

    for (i = 5; i < 8; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x7E + i] + 0x24) + 8);
        panel_record_reset_to_lower(record);
        value = (float)((i - 5) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B0C8, value);
        panel_record_set_position(record, lbl_8034B0C8, value);
    }

    record = (float *)(*(u8 **)(menu_screen_table[0x64] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B0E8, lbl_8034B0EC);
    panel_record_set_position(record, lbl_8034B0E8, lbl_8034B0EC);
}
