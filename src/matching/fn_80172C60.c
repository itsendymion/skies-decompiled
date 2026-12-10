typedef signed short s16;
typedef unsigned char u8;
typedef float f32;

extern u8 menu_screen_table[];

extern const f32 lbl_8034ADFC;
extern const f32 lbl_8034AE00;
extern const f32 lbl_8034AE04;
extern const f32 lbl_8034AE08;
extern const f32 lbl_8034AE10;
extern const f32 lbl_8034AE14;
extern const f32 lbl_8034AE18;
extern const f32 lbl_8034AE1C;
extern const f32 lbl_8034AE20;
extern const f32 lbl_8034AE24;
extern const f32 lbl_8034AE28;

extern void panel_record_set_animation_state(s16 *record, s16 field_42, s16 field_48);
extern void panel_record_start_two_axis(void *record, s16 duration, s16 field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_reset_to_lower(void *record);

void card_screen_start_resource_transitions(void)
{
    void *record;

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 5, lbl_8034AE1C, lbl_8034AE20);
    panel_record_set_animation_state((s16 *)record, 0xF, 0);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x1E8) + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 5, lbl_8034AE1C, lbl_8034AE24);
    panel_record_set_animation_state((s16 *)record, 0xF, 1);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x1EC) + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 5, lbl_8034AE1C, lbl_8034AE28);
    panel_record_set_animation_state((s16 *)record, 0xF, 2);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x224) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE10, lbl_8034ADFC);
    panel_record_set_animation_state((s16 *)record, 0xF, 0);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x21C) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE10, lbl_8034AE00);
    panel_record_set_animation_state((s16 *)record, 0xF, 0);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x228) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE10, lbl_8034AE04);
    panel_record_set_animation_state((s16 *)record, 0xF, 1);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x220) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE10, lbl_8034AE08);
    panel_record_set_animation_state((s16 *)record, 0xF, 1);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x190) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE14, lbl_8034AE18);
    panel_record_set_animation_state((s16 *)record, 0xF, 1);
}
