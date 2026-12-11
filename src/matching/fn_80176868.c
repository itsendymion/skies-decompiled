typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionScreenSetupPayloadRecordsTable {
    void *field_00;
    void *field_04;
    void *field_08;
    u8 field_0c;
    u8 *entries[0xD4];
} SelectionScreenSetupPayloadRecordsTable;

extern SelectionScreenSetupPayloadRecordsTable menu_screen_table;
extern u8 menu_page_records[];

extern const float lbl_8034AEC8;
extern const float lbl_8034AECC;
extern const float lbl_8034AED4;
extern const float lbl_8034AEF4;
extern const float lbl_8034AEF8;
extern const float lbl_8034AF04;
extern const float lbl_8034AF08;
extern const float lbl_8034AF0C;
extern const float lbl_8034AF10;

extern void panel_record_set_target(float *arg0, float arg1, float arg2);
extern void panel_record_set_position(float *arg0, float arg1, float arg2);

void selection_screen_setup_payload_records(void)
{
    u8 *node;
    u8 *payload;
    float *record;
    u32 index;

    node = *(u8 **)((u8 *)&menu_screen_table + 0x1B4);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AEC8, lbl_8034AECC);
    panel_record_set_position(record, lbl_8034AEC8, lbl_8034AECC);

    node = *(u8 **)((u8 *)&menu_screen_table + 0x18C);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AEC8, lbl_8034AECC);
    panel_record_set_position(record, lbl_8034AEC8, lbl_8034AECC);

    node = *(u8 **)((u8 *)&menu_screen_table + 0x184);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AF04, lbl_8034AED4);
    panel_record_set_position(record, lbl_8034AF04, lbl_8034AED4);

    node = *(u8 **)((u8 *)&menu_screen_table + 0x188);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AF04, lbl_8034AF08);
    panel_record_set_position(record, lbl_8034AF04, lbl_8034AF08);

    node = *(u8 **)((u8 *)&menu_screen_table + 0x114);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AF04, lbl_8034AEF8);
    panel_record_set_position(record, lbl_8034AF04, lbl_8034AEF8);

    index = *(u32 *)(menu_page_records + 0x3C4) + 0x43;
    node = menu_screen_table.entries[index];
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AF04, lbl_8034AEF8);
    panel_record_set_position(record, lbl_8034AF04, lbl_8034AEF8);

    node = *(u8 **)((u8 *)&menu_screen_table + 0x19C);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AEF4, lbl_8034AEF8);
    panel_record_set_position(record, lbl_8034AEF4, lbl_8034AEF8);

    node = *(u8 **)((u8 *)&menu_screen_table + 0x190);
    payload = *(u8 **)(node + 0x24);
    record = (float *)(payload + 8);
    panel_record_set_target(record, lbl_8034AF0C, lbl_8034AF10);
    panel_record_set_position(record, lbl_8034AF0C, lbl_8034AF10);
}
