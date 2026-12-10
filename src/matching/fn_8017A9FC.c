typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034B01C;
extern const float lbl_8034B020;
extern const float lbl_8034B024;
extern const float lbl_8034B028;
extern const float lbl_8034B02C;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);
extern void panel_record_reset_to_lower(void *record);

void settings_screen_place_records(void)
{
    float *record;
    int i;
    float value;
    u8 *node;

    node = menu_screen_table[0x21];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B02C, lbl_8034B01C);
    panel_record_set_position(record, lbl_8034B02C, lbl_8034B01C);

    for (i = 0; i < 3; i++) {
        node = menu_screen_table[0x95 + i];
        record = (float *)(*(u8 **)(node + 0x24) + 8);
        value = (float)(((i + 1) << 6) + 0x3D);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034B020, value);
        panel_record_set_position(record, lbl_8034B020, value);
    }

    node = menu_screen_table[0x64];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B024, lbl_8034B028);
    panel_record_set_position(record, lbl_8034B024, lbl_8034B028);
}
