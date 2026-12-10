typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];

extern const f32 lbl_8034B058;
extern const f32 lbl_8034B078;
extern const f32 lbl_8034B07C;
extern const f32 lbl_8034B090;
extern const f32 lbl_8034B094;
extern const f32 lbl_8034B098;

extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_set_animation_state(void *record, u16 field_42, u16 field_48);

void equipment_page_slide_back(void)
{
    int i;
    int base;
    u8 *record;

    switch (*(int *)(menu_page_records + 0x54C)) {
    case 0:
        base = 0x70;
        break;
    case 1:
        base = 0x72;
        break;
    }

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(menu_screen_table[base + i + 4] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B090,
                    (f32)((i + 2) * 0x40 + 0x3D));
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
    panel_record_start_two_axis(record, 6, 4, lbl_8034B094, lbl_8034B078);
    panel_record_set_animation_state(record, 0x0F, 0);

    for (i = 0; i < 7; i++) {
        record = *(u8 **)(menu_screen_table[0x53 + i] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B094, lbl_8034B07C);
        panel_record_set_animation_state(record, 0x0F, 0);
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B058, lbl_8034B098);
    panel_record_set_animation_state(record, 0x0F, 0);
}
