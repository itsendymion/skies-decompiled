typedef unsigned char u8;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const float lbl_8034B258;
extern const float lbl_8034B25C;
extern const float lbl_8034B260;
extern const float lbl_8034B264;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, unsigned short field_48);

void mural_screen_place_rows(void)
{
    int i;
    u8 *state;
    u8 *record;
    float value;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(menu_screen_table[0x20] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B258, lbl_8034B25C);
    panel_record_set_animation_state(record, 0xF, 0);

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(menu_screen_table[0x8D + i] + 0x24) + 8;
        value = (float)(((i + 1) << 6) + 0x3D);
        panel_record_start_two_axis(record, 6, 5, lbl_8034B258, value);
        if (*(int *)(state + 4) == i) {
            panel_record_set_animation_state(record, 0xA, (unsigned short)i);
        } else {
            panel_record_set_animation_state(record, 0xF, (unsigned short)(i + 1));
        }
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B260, lbl_8034B264);
    panel_record_set_animation_state(record, 0xF, 0);
}
