typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];

extern const float lbl_8034AF24;
extern const float lbl_8034AF28;
extern const float lbl_8034AF2C;

extern void panel_record_reset_to_upper(void *record);
extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);

void selection_editor_reset_menu_records(void)
{
    u8 *node;
    float *record;
    u32 index;

    index = *(u32 *)(menu_page_records + 0x7C);
    node = menu_screen_table[index + 4];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_reset_to_upper(record);
    panel_record_set_target(record, lbl_8034AF2C, lbl_8034AF24);
    panel_record_set_position(record, lbl_8034AF2C, lbl_8034AF24);

    index = *(u32 *)(menu_page_records + 0x16C);
    node = menu_screen_table[index + 0x23];
    record = (float *)(*(u8 **)(node + 0x24) + 8);
    panel_record_reset_to_upper(record);
    panel_record_set_target(record, lbl_8034AF2C, lbl_8034AF28);
    panel_record_set_position(record, lbl_8034AF2C, lbl_8034AF28);
}
