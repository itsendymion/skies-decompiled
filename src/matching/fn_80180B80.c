typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034B17C;
extern const float lbl_8034B178;
extern const float lbl_8034B18C;
extern const float lbl_8034B190;
extern const float lbl_8034B19C;
extern const float lbl_8034B1A0;
extern const float lbl_8034B1A8;
extern const float lbl_8034B1AC;
extern const float lbl_8034B1B0;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);

void moonberry_screen_place_records(void)
{
    int i;
    float *record;

    record = (float *)(*(u8 **)(menu_screen_table[0x6E] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B17C, lbl_8034B1A8);
    panel_record_set_position(record, lbl_8034B17C, lbl_8034B1A8);

    record = (float *)(*(u8 **)(menu_screen_table[0x9F] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B1AC, lbl_8034B178);
    panel_record_set_position(record, lbl_8034B1AC, lbl_8034B178);

    record = (float *)(*(u8 **)(menu_screen_table[0xA0] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B1AC, lbl_8034B1B0);
    panel_record_set_position(record, lbl_8034B1AC, lbl_8034B1B0);

    for (i = 0; i < 7; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x4C + i] + 0x24) + 8);
        panel_record_set_target(record, lbl_8034B18C, lbl_8034B190);
        panel_record_set_position(record, lbl_8034B18C, lbl_8034B190);
    }

    record = (float *)(*(u8 **)(menu_screen_table[0x64] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B19C, lbl_8034B1A0);
    panel_record_set_position(record, lbl_8034B19C, lbl_8034B1A0);
}
