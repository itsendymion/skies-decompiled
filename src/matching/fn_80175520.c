typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ThreeSlotPagePlaceWindowsNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ThreeSlotPagePlaceWindowsNode;

extern ThreeSlotPagePlaceWindowsNode *menu_screen_table[];

extern const f32 lbl_8034AE94;
extern const f32 lbl_8034AEAC;
extern const f32 lbl_8034AEB0;
extern const f32 lbl_8034AEB4;

extern void panel_record_reset_to_lower(u8 *record);
extern void panel_record_set_target(u8 *record, f32 first, f32 second);
extern void panel_record_set_position(u8 *record, f32 first, f32 second);

void three_slot_page_place_windows(void)
{
    int i;
    u8 *record;
    f32 position;

    for (i = 0; i < 3; i++) {
        record = menu_screen_table[0x5E + i]->payload_24 + 8;
        position = (f32)(i * 0x58 + 0x3D);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034AEB4, position);
        panel_record_set_position(record, lbl_8034AEB4, position);
    }

    for (i = 0; i < 2; i++) {
        record = menu_screen_table[0x6C + i]->payload_24 + 8;
        position = (f32)(i * 0x40 + 0xC2);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034AE94, position);
        panel_record_set_position(record, lbl_8034AE94, position);
    }

    record = menu_screen_table[0x64]->payload_24 + 8;
    panel_record_set_target(record, lbl_8034AEAC, lbl_8034AEB0);
    panel_record_set_position(record, lbl_8034AEAC, lbl_8034AEB0);
}
