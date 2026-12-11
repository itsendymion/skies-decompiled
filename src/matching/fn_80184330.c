typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct PartyStatusPlaceRowsState {
    u8 pad_00[0x14];
    s32 selected_14;
    u8 pad_18[0x2C];
    s32 base_44;
} PartyStatusPlaceRowsState;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern const f32 lbl_8034B1FC;
extern const f32 lbl_8034B204;
extern const f32 lbl_8034B210;
extern const f32 lbl_8034B214;

extern int field_menu_ship_target_available(void);
extern int party_status_always_true(void);
extern void panel_record_start_two_axis(void *record, int duration, int mode, f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, u16 field_42, u16 field_48);

/* Places the menu row, selection and column markers. */
void party_status_place_rows(void)
{
    PartyStatusPlaceRowsState *state;
    u8 *global;
    int i;
    u8 *record;

    state = *(PartyStatusPlaceRowsState **)(*(u8 **)(field_menu_root + 0x24));
    global = menu_screen_table;

    for (i = 0; i < (s8)global[0x0C]; i++) {
        record = *(u8 **)(*(u8 **)(global + 0x10 + i * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034B210, (f32)(i * 0x40 + 0x3D));
        panel_record_set_animation_state(record, 0x0F, (u16)i);
    }

    if (field_menu_ship_target_available() != 0) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034B210, lbl_8034B204);
        panel_record_set_animation_state(record, 0x0F, 4);

        record = *(u8 **)(((u8 **)(menu_screen_table + 0x1C0))[state->selected_14] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B1FC, lbl_8034B204);
        panel_record_set_animation_state(record, 0x0F, 4);
    }

    for (i = 0; i < (s8)global[0x0C]; i++) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x10 + (state->base_44 + (i * 5 + 6)) * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B1FC, (f32)(i * 0x40 + 0x3D));
        panel_record_set_animation_state(record, 0x0F, (u16)i);
    }

    if (party_status_always_true() == 1) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x24) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034B210, lbl_8034B214);
        panel_record_set_animation_state(record, 0x0F, 6);
    }
}
