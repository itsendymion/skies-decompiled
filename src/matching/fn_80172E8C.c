typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];

extern const f32 lbl_8034ADF8;
extern const f32 lbl_8034ADE4;
extern const f32 lbl_8034ADE8;
extern const f32 lbl_8034ADFC;
extern const f32 lbl_8034AE00;
extern const f32 lbl_8034AE04;
extern const f32 lbl_8034AE08;
extern const f32 lbl_8034AE0C;
extern const f32 lbl_8034AE20;
extern const f32 lbl_8034AE24;
extern const f32 lbl_8034AE28;
extern const f32 lbl_8034AE2C;

extern void panel_record_reset_to_lower(void *record);
extern void panel_record_start_two_axis(void *record, s16 duration, s16 field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_set_animation_state(s16 *record, s16 field_42, s16 field_48);

void card_screen_start_sibling_transitions(void)
{
    u8 *target;
    u8 *record;

    target = *(u8 **)(*(u8 **)(menu_screen_table + 0x218) + 0x24);
    target = *(u8 **)(target + 0xBC);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, 4, lbl_8034AE2C, lbl_8034AE20);
    panel_record_set_animation_state((s16 *)record, 0x0A, 0);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x1E8) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, 4, lbl_8034AE2C, lbl_8034AE24);
    panel_record_set_animation_state((s16 *)record, 0x0A, 1);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x1EC) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, 4, lbl_8034AE2C, lbl_8034AE28);
    panel_record_set_animation_state((s16 *)record, 0x0A, 2);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x224) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034ADF8, lbl_8034ADFC);
    panel_record_set_animation_state((s16 *)record, 0x0A, 0);

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x21C) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, -1, lbl_8034ADF8, lbl_8034AE00);
    panel_record_set_animation_state((s16 *)record, 0x0A, 0);

    if ((*(u32 *)(target + 0x5C) &
         (1u << *(u32 *)(menu_page_records + 0x61C))) != 0) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x228) + 0x24) + 8;
        panel_record_reset_to_lower(record);
        panel_record_start_two_axis(record, 6, -1, lbl_8034ADF8, lbl_8034AE04);
        panel_record_set_animation_state((s16 *)record, 0x0F, 1);

        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x220) + 0x24) + 8;
        panel_record_reset_to_lower(record);
        panel_record_start_two_axis(record, 6, -1, lbl_8034ADF8, lbl_8034AE08);
        panel_record_set_animation_state((s16 *)record, 0x0F, 1);
    }

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x190) + 0x24) + 8;
    panel_record_reset_to_lower(record);
    panel_record_start_two_axis(record, 6, 4, lbl_8034ADE4, lbl_8034AE0C);
    panel_record_set_animation_state((s16 *)record, 0x0F, 1);
}
