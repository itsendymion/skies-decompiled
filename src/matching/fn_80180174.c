typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;

extern u8 *menu_screen_table[];

extern const float lbl_8034B174;
extern const float lbl_8034B178;
extern const float lbl_8034B17C;
extern const float lbl_8034B180;
extern const float lbl_8034B184;

extern void panel_record_finish_animation(void *record);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, u16 field_42, u16 field_48);

void moonberry_screen_slide_count_records(s8 unused, s8 selector)
{
    int mode;
    void *record;
    int first_field_42;
    int second_field_42;
    float first;
    float second;

    switch (selector) {
    case 0:
        first = lbl_8034B174;
        first_field_42 = 10;
        second = lbl_8034B178;
        second_field_42 = 15;
        mode = 4;
        break;
    case 1:
        first = lbl_8034B17C;
        first_field_42 = 15;
        second = lbl_8034B178;
        second_field_42 = 15;
        mode = 5;
        break;
    }

    record = *(u8 **)(menu_screen_table[0x9F] + 0x24) + 8;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, mode, first - lbl_8034B180, second);
    panel_record_set_animation_state(record, first_field_42, 2);

    record = *(u8 **)(menu_screen_table[0xA0] + 0x24) + 8;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, first - lbl_8034B180,
                lbl_8034B184 + second);
    panel_record_set_animation_state(record, second_field_42, 2);
}
