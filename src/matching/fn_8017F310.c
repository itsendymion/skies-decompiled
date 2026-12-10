typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;

extern const float lbl_8034B13C;
extern const double lbl_8034B130;
extern const float lbl_8034B140;
extern const float lbl_8034B128;
extern const float lbl_8034B148;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);

void transition_screen_place_records(void)
{
    int i;
    u8 *state;
    float *record;
    float value;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = (float *)(*(u8 **)(menu_screen_table[
        *(u32 *)(menu_page_records + 0x7C) + 4] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B13C, lbl_8034B140);
    panel_record_set_position(record, lbl_8034B13C, lbl_8034B140);

    for (i = 0; i < 2; i++) {
        if ((*(u32 *)(state + 0x0C) & (1 << i)) != 0) {
            record = (float *)(*(u8 **)(menu_screen_table[0x7C + i] + 0x24) + 8);
            value = (float)((i + 1) * 0x40 + 0x3D);
            panel_record_set_target(record, lbl_8034B148, value);
            panel_record_set_position(record, lbl_8034B148, value);
        }
    }

    record = (float *)(*(u8 **)(menu_screen_table[0x70] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B128, lbl_8034B140);
    panel_record_set_position(record, lbl_8034B128, lbl_8034B140);

    for (i = 0; i < 5; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x7E + i] + 0x24) + 8);
        value = (float)((i + 1) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B128, value);
        panel_record_set_position(record, lbl_8034B128, value);
    }

    for (i = 5; i < 8; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x7E + i] + 0x24) + 8);
        value = (float)((i - 4) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B128, value);
        panel_record_set_position(record, lbl_8034B128, value);
    }
}
