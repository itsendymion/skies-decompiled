typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ThreeSlotPageCloseNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ThreeSlotPageCloseNode;

extern ThreeSlotPageCloseNode *menu_screen_table[];

extern const float lbl_8034AE94;
extern const float lbl_8034AEA8;
extern const float lbl_8034AEAC;
extern const float lbl_8034AEB0;
extern const float lbl_8034AEB4;
extern const float lbl_8034AEC0;

extern void panel_record_start_two_axis(u8 *record, int duration, int field_48,
                        float field_0c, float field_10);
extern void panel_record_set_animation_state(u16 *record, u16 field_42, u16 field_48);

void three_slot_page_close(void)
{
    int index;
    u8 *record;

    record = menu_screen_table[0x26]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE94, lbl_8034AEC0);
    panel_record_set_animation_state((u16 *)record, 0xF, 0);

    record = menu_screen_table[0x6C]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE94, lbl_8034AEA8);
    panel_record_set_animation_state((u16 *)record, 0xF, 1);

    for (index = 0; index < 3; index++) {
        record = menu_screen_table[0x5E + index]->payload_24 + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034AEB4,
                    (float)(index * 0x58 + 0x3D));
        panel_record_set_animation_state((u16 *)record, 0xF, index);
    }

    record = menu_screen_table[0x64]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AEAC, lbl_8034AEB0);
    panel_record_set_animation_state((u16 *)record, 0xF, 0);
}
