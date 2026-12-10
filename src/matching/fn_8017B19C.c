typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const f32 lbl_8034B040;
extern const f32 lbl_8034B050;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, int field_42, u16 field_48);

void route_page_setup_records(void)
{
    int i;
    u8 *state;
    u8 *record;
    f32 value;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(menu_screen_table[0x1E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B040, lbl_8034B050);
    panel_record_set_animation_state(record, 0x0F, 0);

    for (i = 0; i < 2; i++) {
        record = *(u8 **)(menu_screen_table[0x8B + i] + 0x24) + 8;
        value = (f32)((i + 1) * 0x40 + 0x3D);
        panel_record_start_two_axis(record, 6, 4, lbl_8034B040, value);
        if (*(int *)(state + 4) == i) {
            panel_record_set_animation_state(record, 0x0A, (u16)i);
        } else {
            panel_record_set_animation_state(record, 0x0F, (u16)i);
        }
    }
}
