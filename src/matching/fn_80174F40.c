typedef signed char s8;
typedef unsigned char u8;

typedef struct ThreeSlotPageSlideMemberWindowNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ThreeSlotPageSlideMemberWindowNode;

typedef struct ThreeSlotPageSlideMemberWindowGlobal {
    u8 pad_00[0x10];
    ThreeSlotPageSlideMemberWindowNode *entries[0x68];
} ThreeSlotPageSlideMemberWindowGlobal;

typedef struct ThreeSlotPageSlideMemberWindowStateHolder {
    u8 pad_00[0x24];
    u8 **slot_24;
} ThreeSlotPageSlideMemberWindowStateHolder;

extern ThreeSlotPageSlideMemberWindowGlobal menu_screen_table;
extern ThreeSlotPageSlideMemberWindowStateHolder *field_menu_root;

extern const float lbl_8034AE84;
extern const float lbl_8034AE94;
extern const float lbl_8034AE98;
extern const float lbl_8034AE9C;
extern const float lbl_8034AEA0;
extern const float lbl_8034AEA4;
extern const float lbl_8034AEA8;
extern const float lbl_8034AEAC;
extern const float lbl_8034AEB0;
extern const float lbl_8034AEB4;

extern void panel_record_finish_animation(void *resource);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, unsigned short field_48);

void three_slot_page_slide_member_window(s8 value, s8 mode)
{
    u8 *state;
    int i;
    int animation_mode;
    float first;
    float second;
    float third;
    float fourth;
    float fifth;
    float sixth;
    float *record;
    ThreeSlotPageSlideMemberWindowGlobal *global;

    state = *field_menu_root->slot_24;

    switch (mode) {
    case 0:
        record = (float *)(menu_screen_table.entries[*(int *)(state + 0x24)]->payload_24 + 8);
        first = lbl_8034AE9C;
        second = lbl_8034AE98;
        third = lbl_8034AE84;
        fourth = lbl_8034AEA0;
        fifth = lbl_8034AEA4;
        sixth = lbl_8034AEA8;
        animation_mode = 4;
        break;
    case 1:
        record = (float *)(menu_screen_table.entries[*(int *)(state + 0x28)]->payload_24 + 8);
        first = lbl_8034AE94;
        second = lbl_8034AE98;
        third = lbl_8034AEAC;
        fourth = lbl_8034AEB0;
        fifth = lbl_8034AEB4;
        sixth = lbl_8034AEA8;
        animation_mode = 5;
        break;
    }

    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, first, second);
    panel_record_set_animation_state(record, 0xF, 0);

    record = (float *)(menu_screen_table.entries[0x68]->payload_24 + 8);
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, first, sixth);
    panel_record_set_animation_state(record, 0xF, 1);

    global = &menu_screen_table;
    for (i = 0; i < 3; i++) {
        record = (float *)(global->entries[0x5A + i]->payload_24 + 8);
        panel_record_finish_animation(record);
        panel_record_start_two_axis(record, 6, animation_mode, fifth,
                    second + (float)(i * 0x58));
        panel_record_set_animation_state(record, 0xF, (unsigned short)i);
    }

    record = (float *)(menu_screen_table.entries[0x60]->payload_24 + 8);
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, third, fourth);
    panel_record_set_animation_state(record, 0xF, 0);
}
