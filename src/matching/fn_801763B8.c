typedef unsigned char u8;

typedef struct SelectionScreenOpenEmptyPageNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} SelectionScreenOpenEmptyPageNode;

typedef struct SelectionScreenOpenEmptyPageGlobal {
    u8 pad_00[0x10];
    SelectionScreenOpenEmptyPageNode *entries[0x61];
} SelectionScreenOpenEmptyPageGlobal;

typedef struct SelectionScreenOpenEmptyPageConfig {
    u8 pad_00[0x3C4];
    int index_3C4;
} SelectionScreenOpenEmptyPageConfig;

extern SelectionScreenOpenEmptyPageGlobal menu_screen_table;
extern SelectionScreenOpenEmptyPageConfig menu_page_records;

extern const float lbl_8034AED4;
extern const float lbl_8034AEDC;
extern const float lbl_8034AEF4;
extern const float lbl_8034AEF8;
extern const float lbl_8034AEFC;

extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float field_0c, float field_10);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void selection_screen_open_empty_page(void)
{
    void *record;
    int index;

    record = menu_screen_table.entries[0x5D]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AEF4, lbl_8034AED4);
    panel_record_set_animation_state(record, 0xF, 0);

    record = menu_screen_table.entries[0x41]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AEF4, lbl_8034AEF8);
    panel_record_set_animation_state(record, 0xF, 1);

    index = menu_page_records.index_3C4 + 0x43;
    record = menu_screen_table.entries[index]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AEF4, lbl_8034AEF8);
    panel_record_set_animation_state(record, 0xF, 1);

    record = menu_screen_table.entries[0x60]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AEDC, lbl_8034AEFC);
    panel_record_set_animation_state(record, 0xF, 0);
}
