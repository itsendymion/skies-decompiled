typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034B178;
extern const float lbl_8034B17C;
extern const float lbl_8034B18C;
extern const float lbl_8034B190;
extern const float lbl_8034B19C;
extern const float lbl_8034B1A0;
extern const float lbl_8034B1A4;
extern const float lbl_8034B1A8;
extern const float lbl_8034B1AC;
extern const float lbl_8034B1B0;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void moonberry_screen_slide_records_out(void)
{
    int i;
    void *record;

    record = *(u8 **)(menu_screen_table[0x25] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 5, lbl_8034B17C, lbl_8034B1A4);
    panel_record_set_animation_state(record, 0xF, 0);

    record = *(u8 **)(menu_screen_table[0x6E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 5, lbl_8034B17C, lbl_8034B1A8);
    panel_record_set_animation_state(record, 0xF, 1);

    record = *(u8 **)(menu_screen_table[0x9F] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B1AC, lbl_8034B178);
    panel_record_set_animation_state(record, 0xF, 1);

    record = *(u8 **)(menu_screen_table[0xA0] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B1AC, lbl_8034B1B0);
    panel_record_set_animation_state(record, 0xF, 1);

    for (i = 0; i < 7; i++) {
        record = *(u8 **)(menu_screen_table[0x4C + i] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B18C, lbl_8034B190);
        panel_record_set_animation_state(record, 0xF, 0);
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B19C, lbl_8034B1A0);
    panel_record_set_animation_state(record, 0xF, 0);
}
