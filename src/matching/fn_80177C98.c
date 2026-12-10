typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034AF5C;
extern const float lbl_8034AF60;
extern const float lbl_8034AF64;
extern const float lbl_8034AF68;
extern const float lbl_8034AF6C;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);

void selection_editor_set_option_records(void)
{
    int i;
    float *record;

    for (i = 0; i < 7; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x37 + i] + 0x24) + 8);
        panel_record_set_target(record, lbl_8034AF5C, lbl_8034AF60);
        panel_record_set_position(record, lbl_8034AF5C, lbl_8034AF60);
    }

    record = (float *)(*(u8 **)(menu_screen_table[0x65] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AF6C, lbl_8034AF60);
    panel_record_set_position(record, lbl_8034AF6C, lbl_8034AF60);

    record = (float *)(*(u8 **)(menu_screen_table[0x64] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AF64, lbl_8034AF68);
    panel_record_set_position(record, lbl_8034AF64, lbl_8034AF68);
}
