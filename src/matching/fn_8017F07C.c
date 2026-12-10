typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const f32 lbl_8034B10C;
extern const f32 lbl_8034B120;
extern const f32 lbl_8034B124;
extern const f32 lbl_8034B13C;
extern const f32 lbl_8034B140;
extern const f32 lbl_8034B14C;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, int field_42, u16 field_48);
extern void panel_record_reset_to_lower(void *record);

void transition_screen_slide_in(void)
{
    s32 i;
    s32 base;
    s32 count;
    s32 offset;
    u8 *state;
    void *record;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    record = *(u8 **)(menu_screen_table[8] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B13C, lbl_8034B140);
    panel_record_set_animation_state(record, 0xF, 0);

    for (i = 0; i < 2; i++) {
        if ((*(u32 *)(state + 0x0C) & (1 << i)) != 0) {
            record = *(u8 **)(menu_screen_table[0x7C + i] + 0x24) + 8;
            panel_record_start_two_axis(record, 6, -1, lbl_8034B13C,
                        (f32)((i + 1) * 0x40 + 0x3D));
            if (*(s32 *)(state + 4) == i) {
                panel_record_set_animation_state(record, 0xA, i + 1);
            } else {
                panel_record_set_animation_state(record, 0xF, i + 4);
            }
        }
    }

    record = *(u8 **)(menu_screen_table[0x70] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B120, lbl_8034B140);
    panel_record_set_animation_state(record, 0xF, 0);

    switch (*(int *)(state + 0x24)) {
    case 0:
        base = 0x7A;
        count = 5;
        offset = 1;
        break;
    case 1:
        base = 0x7F;
        count = 3;
        offset = 1;
        break;
    }

    for (i = 0; i < count; i++) {
        record = *(u8 **)(menu_screen_table[base + i + 4] + 0x24) + 8;
        panel_record_reset_to_lower(record);
        panel_record_start_two_axis(record, 6, 4, lbl_8034B120,
                    (f32)((offset + i) * 0x40 + 0x3D));
        panel_record_set_animation_state(record, 0xF, i + offset);
        *(f32 *)(*(u8 **)(menu_screen_table[base + i + 4] + 0x24) + 0x74) +=
            lbl_8034B124;
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B10C, lbl_8034B14C);
    panel_record_set_animation_state(record, 0xF, 0);
}
