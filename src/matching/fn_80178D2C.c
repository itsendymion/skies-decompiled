typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *menu_screen_table[];
extern u8 *field_menu_root;

extern const float lbl_8034AF78;
extern const float lbl_8034AF7C;
extern const float lbl_8034AF84;
extern const float lbl_8034AF88;
extern const float lbl_8034AFB4;
extern const float lbl_8034AFB8;
extern const float lbl_8034AFBC;
extern const float lbl_8034AFC0;
extern const float lbl_8034AFC4;
extern const float lbl_8034AFC8;

extern void panel_record_finish_animation(void *record);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void command_column_animate_page(s8 value, s8 mode)
{
    int index;
    u8 *state;
    u8 *record;
    float fixed_first;
    float fixed_second;
    float dynamic_first;
    float dynamic_second;
    float final_first;
    float final_second;
    int animation_mode;

    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    switch (mode) {
    case 0:
        record = *(u8 **)(menu_screen_table[
            *(u32 *)(state + 0x24) + 4] + 0x24) + 8;
        fixed_first = lbl_8034AFBC;
        fixed_second = lbl_8034AFB8;
        dynamic_first = lbl_8034AF78;
        dynamic_second = lbl_8034AF7C;
        final_first = lbl_8034AF88;
        final_second = lbl_8034AFC0;
        animation_mode = 4;
        break;
    case 1:
        record = *(u8 **)(menu_screen_table[
            *(u32 *)(state + 0x28) + 4] + 0x24) + 8;
        fixed_first = lbl_8034AFB4;
        fixed_second = lbl_8034AFB8;
        dynamic_first = lbl_8034AF84;
        dynamic_second = lbl_8034AF7C;
        final_first = lbl_8034AFC4;
        final_second = lbl_8034AFC8;
        animation_mode = 5;
        /* fall through */
    }

    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, animation_mode, dynamic_first,
                dynamic_second);
    panel_record_set_animation_state(record, 0xF, 2);

    record = *(u8 **)(menu_screen_table[0x3E] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, animation_mode, fixed_first, fixed_second);
    panel_record_set_animation_state(record, 0xF, 0);

    for (index = 0; index < 6; index++) {
        record = *(u8 **)(menu_screen_table[0x3F + index] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, fixed_first, fixed_second);
        panel_record_set_animation_state(record, 0xF, 0);
    }

    record = *(u8 **)(menu_screen_table[0x64] + 0x24) + 8;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, animation_mode, final_first, final_second);
    panel_record_set_animation_state(record, 0xF, 3);
}
