typedef unsigned char u8;

typedef int (*Fn80185864Enabled)(void);

extern Fn80185864Enabled formation_slot_available[5];
extern u8 *menu_screen_table[];
extern u8 *field_menu_root;
extern const float lbl_8034B224;
extern const float lbl_8034B22C;
extern const float lbl_8034B230;
extern const float lbl_8034B240;

extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42,
                        unsigned short field_48);

void formation_screen_place_rows_selected_apart(void)
{
    Fn80185864Enabled *enabled;
    u8 **entry;
    int value;
    float position;
    u8 *final_record;
    int i;
    u8 *record;
    u8 *state;

    i = 0;
    value = 61;
    entry = menu_screen_table;
    enabled = formation_slot_available;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
    for (; i < 4; i++, value += 64) {
        if (enabled[i]() != 0) {
            position = (float)value;
            record = *(u8 **)(entry[0x1E + i] + 0x24) + 8;
            if (i == *(int *)(state + 4)) {
                panel_record_start_two_axis(record, 6, 4, lbl_8034B22C, lbl_8034B240);
                panel_record_set_animation_state(record, 0xF, (unsigned short)i);
            } else {
                panel_record_start_two_axis(record, 6, 5, lbl_8034B224, position);
                panel_record_set_animation_state(record, 0xF, (unsigned short)(i + 1));
            }
        }
    }

    final_record = *(u8 **)(menu_screen_table[0x22] + 0x24) + 8;
    panel_record_start_two_axis(final_record, 6, 5, lbl_8034B224, lbl_8034B230);
    if (*(int *)(state + 4) == 4) {
        panel_record_set_animation_state(final_record, 0xA, 5);
    } else {
        panel_record_set_animation_state(final_record, 0xF, 6);
    }
}
