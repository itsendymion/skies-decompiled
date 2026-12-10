typedef unsigned char u8;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const float lbl_8034B040;
extern const float lbl_8034B050;
extern const float lbl_8034B054;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42,
                        unsigned short field_48);

void route_page_slide_unselected_out(void)
{
    int i;
    u8 *state;
    u8 *record;
    float value;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(menu_screen_table[0x1E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B054, lbl_8034B050);
    panel_record_set_animation_state(record, 0xF, 0);

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(menu_screen_table[0x8B + i] + 0x24) + 8;
        value = (float)(((i + 1) << 6) + 0x3D);
        if (i == *(int *)(state + 4)) {
            panel_record_start_two_axis(record, 6, 4, lbl_8034B040, lbl_8034B050);
            panel_record_set_animation_state(record, 0xF, (unsigned short)i);
        } else {
            panel_record_start_two_axis(record, 6, 5, lbl_8034B054, value);
            panel_record_set_animation_state(record, 0xF, (unsigned short)i);
        }
    }
}
