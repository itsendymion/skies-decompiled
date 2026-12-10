typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 *field_menu_root;

extern const f32 lbl_8034B0C4;
extern const f32 lbl_8034B0C8;
extern const f32 lbl_8034B0DC;
extern const f32 lbl_8034B0E0;
extern const f32 lbl_8034B0E4;
extern const f32 lbl_8034B0E8;
extern const f32 lbl_8034B0EC;
extern const f32 lbl_8034B0F4;
extern const f32 lbl_8034B0F8;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void two_tab_list_slide_page_out(void)
{
    int i;
    int base;
    int count;
    int offset;
    u8 *state;
    void *record;
    f32 value;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(menu_screen_table[8] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B0DC, lbl_8034B0F4);
    panel_record_set_animation_state(record, 0xF, 0);

    record = *(u8 **)(menu_screen_table[*(u32 *)(menu_page_records + 0x1E4) + 0x7C] +
                       0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B0DC, lbl_8034B0F8);
    panel_record_set_animation_state(record, 0xF, 1);

    record = *(u8 **)(menu_screen_table[0x72] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B0DC, lbl_8034B0E0);
    panel_record_set_animation_state(record, 0xF, 2);

    record = *(u8 **)(menu_screen_table[0x73] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B0DC, lbl_8034B0E4);
    panel_record_set_animation_state(record, 0xF, 3);

    switch (*(int *)(state + 0x24)) {
    case 0:
        base = 0x7A;
        count = 5;
        offset = 0;
        break;
    case 1:
        base = 0x7F;
        count = 3;
        offset = 0;
        break;
    }

    for (i = 0; i < count; i++) {
        record = *(u8 **)(menu_screen_table[base + i + 4] + 0x24) + 8;
        value = (f32)((offset + i) * 0x40 + 0x3D);
        panel_record_start_two_axis(record, 6, 5, lbl_8034B0C8, value);
        panel_record_set_animation_state(record, 0xF, (u16)(i + offset));
        *(f32 *)(*(u8 **)(menu_screen_table[base + i + 4] + 0x24) + 0x74) -=
            lbl_8034B0C4;
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B0E8, lbl_8034B0EC);
    panel_record_set_animation_state(record, 0xF, 0);
}
