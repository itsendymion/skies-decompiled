typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef int (*Fn8017A754Callback)(void);

extern u8 *menu_screen_table[];
extern Fn8017A754Callback settings_option_available[3];

extern const f32 lbl_8034B018;
extern const f32 lbl_8034B01C;
extern const f32 lbl_8034B020;
extern const f32 lbl_8034B024;
extern const f32 lbl_8034B028;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, int field_42, u16 field_48);

void settings_screen_publish_endpoints(void)
{
    int i;
    u8 *record;
    f32 value;

    record = *(u8 **)(menu_screen_table[0x21] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B018, lbl_8034B01C);
    panel_record_set_animation_state(record, 0x0F, 0);

    for (i = 0; i < 3; i++) {
        record = *(u8 **)(menu_screen_table[0x95 + i] + 0x24) + 8;
        value = (f32)((i + 1) * 0x40 + 0x3D);
        panel_record_start_two_axis(record, 6, 5, lbl_8034B020, value);
        if (settings_option_available[i]() == 1) {
            panel_record_set_animation_state(record, 0x0A, 0);
        } else {
            panel_record_set_animation_state(record, 0x0F, 0);
        }
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034B024, lbl_8034B028);
    panel_record_set_animation_state(record, 0x0F, 0);
}
