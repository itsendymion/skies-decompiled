typedef unsigned char u8;
typedef unsigned short u16;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];

extern const double lbl_8034B088;
extern const float lbl_8034B070;
extern const float lbl_8034B074;
extern const float lbl_8034B078;
extern const float lbl_8034B07C;
extern const float lbl_8034B080;
extern const float lbl_8034B084;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, u16 field_48);

void equipment_page_slide_in(void)
{
    int i;
    int base;
    u8 *record;
    float value;

    switch (*(int *)(menu_page_records + 0x54C)) {
    case 0:
        base = 0x70;
        break;
    case 1:
        base = 0x72;
        break;
    }

    for (i = 0; i < 2; i++) {
        value = (float)((i + 2) * 0x40 + 0x3D);
        record = *(u8 **)(menu_screen_table[base + i + 4] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034B070, value);
        panel_record_set_animation_state(record, 0x0A, (u16)i);
    }

    switch (*(int *)(menu_page_records + 0x54C)) {
    case 0:
        base = 0x74;
        break;
    case 1:
        base = 0x75;
        break;
    }

    record = *(u8 **)(menu_screen_table[base + 4] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B074, lbl_8034B078);
    panel_record_set_animation_state(record, 0x0F, 0);

    for (i = 0; i < 7; i++) {
        record = *(u8 **)(menu_screen_table[0x53 + i] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B074, lbl_8034B07C);
        panel_record_set_animation_state(record, 0x0F, 0);
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B080, lbl_8034B084);
    panel_record_set_animation_state(record, 0x0F, 0);
}
