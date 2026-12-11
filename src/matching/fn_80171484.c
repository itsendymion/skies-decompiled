typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct CharacterScreenPlaceRowsRecord {
    u8 pad_00[0x04];
    s32 selected_04;
    u8 pad_08[0x04];
    u32 flags_0C;
    u8 pad_10[0x14];
    u32 field_24;
    u8 pad_28[0x1C];
    s32 state_44;
} CharacterScreenPlaceRowsRecord;

typedef struct CharacterScreenPlaceRowsNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CharacterScreenPlaceRowsNode;

typedef struct CharacterScreenPlaceRowsOwner {
    u8 pad_00[0x24];
    CharacterScreenPlaceRowsRecord **holder_24;
} CharacterScreenPlaceRowsOwner;

extern u8 menu_page_records[];
extern CharacterScreenPlaceRowsNode *menu_screen_table[];
extern s8 game_progress[];
extern CharacterScreenPlaceRowsOwner *field_menu_root;
extern const f32 lbl_8034ADA4;
extern const f32 lbl_8034ADA8;
extern const f32 lbl_8034ADAC;
extern const f32 lbl_8034ADC4;
extern const f32 lbl_8034ADC8;
extern void panel_record_set_animation_state(void *record, u16 duration, u16 selector);
extern void panel_record_start_two_axis(void *record, u16 duration, s16 target, f32 x, f32 y);
extern int field_menu_feature_always_on(void);

void character_screen_place_rows(void)
{
    int i;
    int j;
    int base;
    int count;
    int last;
    CharacterScreenPlaceRowsRecord *entry;
    CharacterScreenPlaceRowsRecord *owner;
    owner = field_menu_root->holder_24[0];
    entry = (CharacterScreenPlaceRowsRecord *)
        (menu_screen_table[4 + *(u32 *)(menu_page_records + 0x7C)]->payload_24 + 0x8);
    panel_record_start_two_axis(entry, 6, 4, lbl_8034ADC8, lbl_8034ADC4);
    panel_record_set_animation_state(entry, 0xF, 0);
    for (i = 0; i < 4; i++) {
        if ((owner->flags_0C & (1u << i)) != 0) {
            f32 value = (f32)(((i + 1) << 6) + 0x3D);
            entry = (CharacterScreenPlaceRowsRecord *)
                (menu_screen_table[35 + i]->payload_24 + 0x8);
            panel_record_start_two_axis(entry, 6, -1, lbl_8034ADC8, value);
            if (owner->selected_04 == i) {
                panel_record_set_animation_state(entry, 0xA, (u16)(i + 1));
            } else {
                panel_record_set_animation_state(entry, 0xF, (u16)(i + 2));
            }
        }
    }
    switch (owner->state_44) {
    case 0:
        base = 35;
        count = 4;
        last = 3;
        break;
    case 1:
        base = 39;
        count = 5;
        last = 4;
        break;
    case 2:
        base = 44;
        count = 6;
        last = 5;
        break;
    }
    for (j = 0; j < count; j++) {
        entry = (CharacterScreenPlaceRowsRecord *)
            (menu_screen_table[base + j + 4]->payload_24 + 0x8);
        if (last == j) {
            panel_record_start_two_axis(entry, 6, 4, lbl_8034ADA4, lbl_8034ADA8);
            panel_record_set_animation_state(entry, 0xF, 6);
        } else {
            f32 value = (f32)(j * 0x40 + 0x3D);
            panel_record_start_two_axis(entry, 6, 4, lbl_8034ADA4, value);
            panel_record_set_animation_state(entry, 0xF, (u16)(j + 1));
        }
    }
    if (game_progress[owner->field_24 + 0x328] == 0 &&
        field_menu_feature_always_on() != 0 && owner->state_44 == 0) {
        entry = (CharacterScreenPlaceRowsRecord *)(menu_screen_table[54]->payload_24 + 0x8);
        panel_record_start_two_axis(entry, 6, 4, lbl_8034ADA4, lbl_8034ADAC);
        panel_record_set_animation_state(entry, 0xF, 5);
    }
}
