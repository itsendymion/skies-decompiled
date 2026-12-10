typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034B150;
extern const float lbl_8034B174;
extern const float lbl_8034B190;
extern const float lbl_8034B194;
extern const float lbl_8034B198;
extern const float lbl_8034B1A8;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void moonberry_screen_slide_records_in(void)
{
    int i;
    void *record;

    record = *(u8 **)(menu_screen_table[0x6E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034B174, lbl_8034B1A8);
    panel_record_set_animation_state(record, 0xA, 0);

    for (i = 0; i < 7; i++) {
        record = *(u8 **)(menu_screen_table[0x4C + i] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B194, lbl_8034B190);
        panel_record_set_animation_state(record, 0xF, 0);
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B150, lbl_8034B198);
    panel_record_set_animation_state(record, 0xF, 0);
}
