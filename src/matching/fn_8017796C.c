typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;

extern const float lbl_8034AF28;
extern const float lbl_8034AF2C;
extern const float lbl_8034AF5C;
extern const float lbl_8034AF60;
extern const float lbl_8034AF64;
extern const float lbl_8034AF68;

extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float field_0c, float field_10);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void selection_editor_setup_closing_records(void)
{
    float *record;
    u8 *state;
    int index;
    void *first_record;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    first_record = *(u8 **)(menu_screen_table[*(u32 *)(menu_page_records + 0x16C) + 0x23] + 0x24) + 8;
    panel_record_start_two_axis(first_record, 6, 5, lbl_8034AF2C, lbl_8034AF28);
    panel_record_set_animation_state(first_record, 0xF, 0);

    record = (float *)(*(u8 **)(menu_screen_table[0x37] + 0x24) + 8);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF5C, lbl_8034AF60);
    panel_record_set_animation_state(record, 0xF, 0);

    for (index = 0; index < 6; index++) {
        if (*(u32 *)(state + 0x1C) & (1u << index)) {
            record = (float *)(*(u8 **)(menu_screen_table[0x38 + index] + 0x24) + 8);
            panel_record_start_two_axis(record, 6, -1, lbl_8034AF5C, lbl_8034AF60);
            panel_record_set_animation_state(record, 0xF, 0);
        }
    }

    record = (float *)(*(u8 **)(menu_screen_table[0x64] + 0x24) + 8);
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF64, lbl_8034AF68);
    panel_record_set_animation_state(record, 0xF, 0);
}
