typedef unsigned char u8;

extern u8 *menu_screen_table[];

extern const float lbl_8034B040;
extern const float lbl_8034B050;
extern const float lbl_8034B054;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);
extern void panel_record_reset_to_lower(void *record);

void route_page_place_records_state0(void)
{
    int i;
    u8 *node;
    float *record;
    float value;

    node = menu_screen_table[0x1E];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_set_target(record, lbl_8034B040, lbl_8034B050);
    panel_record_set_position(record, lbl_8034B040, lbl_8034B050);

    for (i = 0; i < 2; i++) {
        node = menu_screen_table[0x8B + i];
        record = (float *)(*(u8 **)(node + 0x24) + 8);
        value = (float)(((i + 1) << 6) + 0x3D);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034B054, value);
        panel_record_set_position(record, lbl_8034B054, value);
    }
}
