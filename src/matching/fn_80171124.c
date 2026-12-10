typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80171124Record {
    u8 pad_00[0x0C];
    u32 flags_0C;
    u8 pad_10[0x14];
    u32 field_24;
    u8 pad_28[0x1C];
    u32 state_44;
} Fn80171124Record;

typedef struct Fn80171124Node {
    u8 pad_00[0x24];
    u8 *payload_24;
} Fn80171124Node;

typedef struct Fn80171124Owner {
    u8 pad_00[0x24];
    Fn80171124Record **holder_24;
} Fn80171124Owner;

extern u8 menu_page_records[];
extern Fn80171124Node *menu_screen_table[];
extern s8 game_progress[];
extern Fn80171124Owner *field_menu_root;

extern const f32 lbl_8034ADA8;
extern const f32 lbl_8034ADAC;
extern const f32 lbl_8034ADB0;
extern const f32 lbl_8034ADC0;
extern const f32 lbl_8034ADC4;

extern void panel_record_set_animation_state(void *record, u16 duration, u16 selector);
extern void panel_record_start_two_axis(void *record, u16 duration, s16 target, f32 x, f32 y);
extern int field_menu_feature_always_on(void);

void character_screen_close_confirm_rows(void)
{
    int i;
    int j;
    Fn80171124Record *entry;
    Fn80171124Record *owner;

    owner = field_menu_root->holder_24[0];
    entry = (Fn80171124Record *)
        (menu_screen_table[4 + *(u32 *)(menu_page_records + 0x7C)]->payload_24 + 0x8);
    panel_record_start_two_axis(entry, 6, 4, lbl_8034ADC0, lbl_8034ADC4);
    panel_record_set_animation_state(entry, 0xF, 0);

    for (i = 0; i < 4; i++) {
        if ((owner->flags_0C & (1u << i)) != 0) {
            f32 value = (f32)(((i + 1) << 6) + 0x3D);

            entry = (Fn80171124Record *)
                (menu_screen_table[35 + i]->payload_24 + 0x8);
            panel_record_start_two_axis(entry, 6, -1, lbl_8034ADC0, value);
            panel_record_set_animation_state(entry, 0xF, (u16)(i + 2));
        }
    }

    switch (owner->state_44) {
    case 0:
        for (j = 0; j < 4; j++) {
            entry = (Fn80171124Record *)
                (menu_screen_table[39 + j]->payload_24 + 0x8);

            if (j == 3) {
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, lbl_8034ADA8);
                panel_record_set_animation_state(entry, 0xF, 6);
            } else {
                f32 value = (f32)(j * 0x40 + 0x3D);
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, value);
                panel_record_set_animation_state(entry, 0xF, (u16)(j + 1));
            }
        }

        if (game_progress[owner->field_24 + 0x328] == 0 &&
            field_menu_feature_always_on() != 0) {
            entry = (Fn80171124Record *)(menu_screen_table[54]->payload_24 + 0x8);
            panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, lbl_8034ADAC);
            panel_record_set_animation_state(entry, 0xF, 5);
        }
        break;

    case 1:
        for (j = 0; j < 5; j++) {
            entry = (Fn80171124Record *)
                (menu_screen_table[43 + j]->payload_24 + 0x8);

            if (j == 4) {
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, lbl_8034ADA8);
                panel_record_set_animation_state(entry, 0xF, 6);
            } else {
                f32 value = (f32)(j * 0x40 + 0x3D);
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, value);
                panel_record_set_animation_state(entry, 0xF, (u16)(j + 1));
            }
        }
        break;

    case 2:
        for (j = 0; j < 6; j++) {
            f32 value = (f32)(j * 0x40 + 0x3D);

            entry = (Fn80171124Record *)
                (menu_screen_table[48 + j]->payload_24 + 0x8);
            panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, value);
            panel_record_set_animation_state(entry, 0xF, (u16)(j + 1));
        }
        break;
    }
}
