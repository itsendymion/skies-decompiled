typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const float lbl_8034AFB8;
extern const float lbl_8034AFBC;
extern const float lbl_8034AF88;
extern const float lbl_8034AFC0;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void command_column_setup_opening_records(void)
{
    int index;
    u8 *state;
    u8 *record;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    *(u32 *)(state + 0x04) = 0;
    *(u32 *)(state + 0x08) = 0;

    record = *(u8 **)(menu_screen_table[0x3E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AFBC, lbl_8034AFB8);
    panel_record_set_animation_state(record, 0x0F, 0);

    for (index = 0; index < 6; index++) {
        if ((*(u32 *)(state + 0x1C) & (1u << index)) != 0) {
            record = *(u8 **)(menu_screen_table[0x3F + index] + 0x24) + 8;
            panel_record_start_two_axis(record, 6, -1, lbl_8034AFBC, lbl_8034AFB8);
            panel_record_set_animation_state(record, 0x0F, 0);
        }
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF88, lbl_8034AFC0);
    panel_record_set_animation_state(record, 0x0F, 0);
}
