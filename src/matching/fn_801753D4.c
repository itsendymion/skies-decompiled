typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;

extern const f32 lbl_8034AE84;
extern const f32 lbl_8034AE9C;
extern const f32 lbl_8034AEA0;
extern const f32 lbl_8034AEA4;
extern const f32 lbl_8034AEA8;
extern const f64 lbl_8034AEB8;

extern void panel_record_start_two_axis(void *record, s16 duration, s16 field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_set_animation_state(u16 *record, s16 field_42, u16 field_48);

void three_slot_page_open_windows(void)
{
    int i;
    u8 *state;
    u8 *record;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x1B0) + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE9C, lbl_8034AEA8);
    panel_record_set_animation_state((u16 *)record, 0x0A, 0);

    for (i = 0; i < 3; i++) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x178 + i * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034AEA4,
                    (f32)(i * 0x58 + 0x3D));
        if (i == *(int *)(state + 4)) {
            panel_record_set_animation_state((u16 *)record, 0x0A, i);
        } else {
            panel_record_set_animation_state((u16 *)record, 0x0F, i + 1);
        }
    }

    record = *(u8 **)(*(u8 **)(menu_screen_table + 0x190) + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AE84, lbl_8034AEA0);
    panel_record_set_animation_state((u16 *)record, 0x0F, 0);
}
