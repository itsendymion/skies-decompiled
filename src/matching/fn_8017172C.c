typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern const f32 lbl_8034ADA8;
extern const f32 lbl_8034ADAC;
extern const f32 lbl_8034ADB0;
extern const f32 lbl_8034ADC0;
extern const f32 lbl_8034ADC4;
extern const f32 lbl_8034ADC8;
extern void panel_record_set_target(f32 *, f32, f32);
extern void panel_record_set_position(f32 *, f32, f32);
extern int field_menu_feature_always_on(void);

void character_screen_place_node_boxes(void)
{
    int i;
    u32 index;
    f32 *record;
    f32 value;
    f32 second_a;
    f32 first_a;
    f32 second_b;
    f32 first_b;

    index = *(u32 *)(menu_page_records + 0x7C);
    record = (f32 *)(*(u8 **)(menu_screen_table[index + 4] + 0x24) + 8);
    panel_record_set_target(record, lbl_8034ADC8, lbl_8034ADC4);
    panel_record_set_position(record, lbl_8034ADC8, lbl_8034ADC4);
    for (i = 0; i < 4; i++) {
        record = (f32 *)(*(u8 **)(menu_screen_table[0x23 + i] + 0x24) + 8);
        value = (f32)((i + 1) * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034ADC0, value);
        panel_record_set_position(record, lbl_8034ADC0, value);
    }
    for (i = 0; i < 4; i++) {
        record = (f32 *)(*(u8 **)(menu_screen_table[0x27 + i] + 0x24) + 8);
        if (i == 3) {
            first_a = lbl_8034ADB0;
            second_a = lbl_8034ADA8;
        } else {
            second_a = (f32)(i * 0x40 + 0x3D);
            first_a = lbl_8034ADB0;
        }
        panel_record_set_target(record, first_a, second_a);
        panel_record_set_position(record, first_a, second_a);
    }
    for (i = 0; i < 5; i++) {
        record = (f32 *)(*(u8 **)(menu_screen_table[0x2B + i] + 0x24) + 8);
        if (i == 4) {
            first_b = lbl_8034ADB0;
            second_b = lbl_8034ADA8;
        } else {
            second_b = (f32)(i * 0x40 + 0x3D);
            first_b = lbl_8034ADB0;
        }
        panel_record_set_target(record, first_b, second_b);
        panel_record_set_position(record, first_b, second_b);
    }
    for (i = 0; i < 6; i++) {
        record = (f32 *)(*(u8 **)(menu_screen_table[0x30 + i] + 0x24) + 8);
        value = (f32)(i * 0x40 + 0x3D);
        panel_record_set_target(record, lbl_8034ADB0, value);
        panel_record_set_position(record, lbl_8034ADB0, value);
    }
    if (field_menu_feature_always_on() != 0) {
        record = (f32 *)(*(u8 **)(menu_screen_table[0x36] + 0x24) + 8);
        panel_record_set_target(record, lbl_8034ADB0, lbl_8034ADAC);
        panel_record_set_position(record, lbl_8034ADB0, lbl_8034ADAC);
    }
}
