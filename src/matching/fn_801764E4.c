typedef unsigned char u8;

typedef struct Fn801764E4Node {
    u8 pad_00[0x24];
    u8 *payload_24;
} Fn801764E4Node;

typedef struct Fn801764E4Global {
    u8 pad_00[0x10];
    Fn801764E4Node *entries[0x70];
} Fn801764E4Global;

typedef struct Fn801764E4Config {
    u8 pad_00[0x3C4];
    int index_3C4;
} Fn801764E4Config;

extern Fn801764E4Global menu_screen_table;
extern Fn801764E4Config menu_page_records;

extern const float lbl_8034AEC8;
extern const float lbl_8034AECC;
extern const float lbl_8034AED4;
extern const float lbl_8034AEF8;
extern const float lbl_8034AF00;
extern const float lbl_8034AF04;
extern const float lbl_8034AF08;
extern const float lbl_8034AF0C;
extern const float lbl_8034AF10;

extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float field_0c, float field_10);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void selection_screen_close_page(void)
{
    void *record;
    int index;

    record = menu_screen_table.entries[0x68]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AEC8, lbl_8034AF00);
    panel_record_set_animation_state(record, 0x0A, 1);

    record = menu_screen_table.entries[0x69]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AEC8, lbl_8034AECC);
    panel_record_set_animation_state(record, 0x0A, 2);

    record = menu_screen_table.entries[0x5D]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AF04, lbl_8034AED4);
    panel_record_set_animation_state(record, 0x0F, 0);

    record = menu_screen_table.entries[0x5E]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF04, lbl_8034AF08);
    panel_record_set_animation_state(record, 0x0F, 0);

    record = menu_screen_table.entries[0x41]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF04, lbl_8034AEF8);
    panel_record_set_animation_state(record, 0x0F, 1);

    index = menu_page_records.index_3C4 + 0x43;
    record = menu_screen_table.entries[index]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF04, lbl_8034AEF8);
    panel_record_set_animation_state(record, 0x0F, 1);

    record = menu_screen_table.entries[0x60]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF0C, lbl_8034AF10);
    panel_record_set_animation_state(record, 0x0F, 0);
}
