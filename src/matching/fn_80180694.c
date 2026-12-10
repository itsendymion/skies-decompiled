typedef signed char s8;
typedef unsigned char u8;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const float lbl_8034B150;
extern const float lbl_8034B174;
extern const float lbl_8034B18C;
extern const float lbl_8034B190;
extern const float lbl_8034B194;
extern const float lbl_8034B198;
extern const float lbl_8034B19C;
extern const float lbl_8034B1A0;
extern const float lbl_8034B178;
extern const float lbl_8034B17C;
extern const float lbl_8034B188;

extern void panel_record_finish_animation(void *record);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void moonberry_screen_slide_list(void *unused, s8 mode)
{
    int i;
    int field_48;
    float first;
    float second;
    float first_record;
    float second_record;
    float final_first;
    float final_second;
    void *record;
    u8 *state;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    switch (mode) {
    case 0:
        record = *(u8 **)(menu_screen_table[*(int *)(state + 0x24) + 4] + 0x24) + 8;
        first = lbl_8034B194;
        second = lbl_8034B190;
        first_record = lbl_8034B174;
        second_record = lbl_8034B188;
        final_first = lbl_8034B150;
        final_second = lbl_8034B198;
        field_48 = 4;
        break;
    case 1:
        record = *(u8 **)(menu_screen_table[*(int *)(state + 0x28) + 4] + 0x24) + 8;
        first = lbl_8034B18C;
        second = lbl_8034B190;
        first_record = lbl_8034B17C;
        second_record = lbl_8034B188;
        final_first = lbl_8034B19C;
        final_second = lbl_8034B1A0;
        field_48 = 5;
    }

    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, field_48, first_record, second_record);
    panel_record_set_animation_state(record, 0xF, 2);

    record = *(u8 **)(menu_screen_table[0x4C] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, field_48, first, second);
    panel_record_set_animation_state(record, 0xF, 0);

    for (i = 0; i < 6; i++) {
        record = *(u8 **)(menu_screen_table[0x4D + i] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, first, second);
        panel_record_set_animation_state(record, 0xF, 0);
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, field_48, final_first, final_second);
    panel_record_set_animation_state(record, 0xF, 3);
}
