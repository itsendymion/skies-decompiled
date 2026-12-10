typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;

extern const float lbl_8034AF80;
extern const float lbl_8034AF84;
extern const float lbl_8034AFB4;
extern const float lbl_8034AFB8;
extern const float lbl_8034AFC4;
extern const float lbl_8034AFC8;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void command_column_setup_closing_records(void)
{
    int i;
    u8 *state;
    u8 *record;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(menu_screen_table[
        *(u32 *)(menu_page_records + 0x16C) + 0x23] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 5, lbl_8034AF84, lbl_8034AF80);
    panel_record_set_animation_state(record, 0xF, 0);

    record = *(u8 **)(menu_screen_table[0x3E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AFB4, lbl_8034AFB8);
    panel_record_set_animation_state(record, 0xF, 0);

    for (i = 0; i < 6; i++) {
        if ((*(u32 *)(state + 0x1C) & (1u << i)) != 0) {
            record = *(u8 **)(menu_screen_table[0x3F + i] + 0x24) + 8;
            panel_record_start_two_axis(record, 6, -1, lbl_8034AFB4, lbl_8034AFB8);
            panel_record_set_animation_state(record, 0xF, 0);
        }
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AFC4, lbl_8034AFC8);
    panel_record_set_animation_state(record, 0xF, 0);
}
