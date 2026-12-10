typedef unsigned char u8;
typedef float f32;

extern u8 *menu_screen_table[];

extern const f32 lbl_8034B070;
extern const f32 lbl_8034B074;
extern const f32 lbl_8034B078;
extern const f32 lbl_8034B07C;
extern const f32 lbl_8034B080;
extern const f32 lbl_8034B084;
extern const f32 lbl_8034B094;

extern void panel_record_set_target(void *record, f32 first, f32 second);
extern void panel_record_set_position(void *record, f32 first, f32 second);

void equipment_page_place_records(void)
{
    int i;
    f32 value;
    void *record;

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(*(u8 **)((u8 *)menu_screen_table + (0x70 + i) * 4 + 0x10) + 0x24) + 8;
        value = (f32)((i + 2) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B070, value);
        panel_record_set_position(record, lbl_8034B070, value);
    }

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(*(u8 **)((u8 *)menu_screen_table + (0x72 + i) * 4 + 0x10) + 0x24) + 8;
        value = (f32)((i + 2) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034B070, value);
        panel_record_set_position(record, lbl_8034B070, value);
    }

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(*(u8 **)((u8 *)menu_screen_table + (0x74 + i) * 4 + 0x10) + 0x24) + 8;
        panel_record_set_target(record, lbl_8034B074, lbl_8034B078);
        panel_record_set_position(record, lbl_8034B074, lbl_8034B078);
    }

    for (i = 0; i < 7; i++) {
        record = *(u8 **)(menu_screen_table[0x53 + i] + 0x24) + 8;
        panel_record_set_target(record, lbl_8034B074, lbl_8034B07C);
        panel_record_set_position(record, lbl_8034B074, lbl_8034B07C);
    }

    record = *(u8 **)(menu_screen_table[0x69] + 0x24) + 8;
    panel_record_set_target(record, lbl_8034B094, lbl_8034B07C);
    panel_record_set_position(record, lbl_8034B094, lbl_8034B07C);

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_set_target(record, lbl_8034B080, lbl_8034B084);
    panel_record_set_position(record, lbl_8034B080, lbl_8034B084);
}
