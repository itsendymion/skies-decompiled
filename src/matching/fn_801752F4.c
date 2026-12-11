typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ThreeSlotPageCloseWindowsNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ThreeSlotPageCloseWindowsNode;

extern ThreeSlotPageCloseWindowsNode *menu_screen_table[];

extern const f32 lbl_8034AEAC;
extern const f32 lbl_8034AEB0;
extern const f32 lbl_8034AEB4;

extern void panel_record_start_two_axis(u8 *record, int duration, int field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_set_animation_state(u16 *record, u16 field_42, u16 field_48);

void three_slot_page_close_windows(void)
{
    int i;
    u8 *record;

    for (i = 0; i < 3; i++) {
        record = menu_screen_table[0x5E + i]->payload_24 + 8;

        panel_record_start_two_axis(record, 6, 5, lbl_8034AEB4,
                    (f32)(i * 0x58 + 0x3D));
        panel_record_set_animation_state((u16 *)record, 0xF, i);
    }

    record = menu_screen_table[0x64]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AEAC, lbl_8034AEB0);
    panel_record_set_animation_state((u16 *)record, 0xF, 0);
}
