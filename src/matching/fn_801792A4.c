typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034AFB4;
extern const float lbl_8034AFB8;
extern const float lbl_8034AFBC;
extern const float lbl_8034AFC4;
extern const float lbl_8034AFC8;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);

void command_column_set_option_records(void)
{
    int i;
    float *record;

    for (i = 0; i < 7; i++) {
        record = (float *)(*(u8 **)(menu_screen_table[0x3E + i] + 0x24) + 8);
        panel_record_set_target(record, lbl_8034AFB4, lbl_8034AFB8);
        panel_record_set_position(record, lbl_8034AFB4, lbl_8034AFB8);
    }

    record = (float *)(*(u8 **)(menu_screen_table[0x66] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AFBC, lbl_8034AFB8);
    panel_record_set_position(record, lbl_8034AFBC, lbl_8034AFB8);

    record = (float *)(*(u8 **)(menu_screen_table[0x64] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034AFC4, lbl_8034AFC8);
    panel_record_set_position(record, lbl_8034AFC4, lbl_8034AFC8);
}
