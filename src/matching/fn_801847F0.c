typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct PartyStatusPlaceRowsCursorState {
    u8 pad_00[0x04];
    s32 cursor_04;
    u8 pad_08[0x0C];
    s32 selected_14;
    u8 pad_18[0x2C];
    s32 base_44;
} PartyStatusPlaceRowsCursorState;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern const f32 lbl_8034B200;
extern const f32 lbl_8034B204;
extern const f32 lbl_8034B214;
extern const f32 lbl_8034B218;

extern int field_menu_ship_target_available(void);
extern int party_status_always_true(void);
extern void panel_record_start_two_axis(void *record, int duration, int mode, f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, u16 field_42, u16 field_48);

/*
 * Cursor variant of party_status_place_rows: places the menu rows, selection and column markers at the alternate positions and
 * gives the row under the cursor (state->cursor_04) the highlighted style 0x0A instead of 0x0F.
 */
void party_status_place_rows_cursor(void)
{
    PartyStatusPlaceRowsCursorState *state;
    u8 *global;
    int i;
    u8 *record;

    state = *(PartyStatusPlaceRowsCursorState **)(*(u8 **)(field_menu_root + 0x24));
    global = menu_screen_table;

    for (i = 0; i < (s8)global[0x0C]; i++) {
        record = *(u8 **)(*(u8 **)(global + 0x10 + i * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B218, (f32)(i * 0x40 + 0x3D));
        if (state->cursor_04 == i) {
            panel_record_set_animation_state(record, 0x0A, (u16)i);
        } else {
            panel_record_set_animation_state(record, 0x0F, (u16)i);
        }
    }

    if (field_menu_ship_target_available() != 0) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B218, lbl_8034B204);
        if (state->cursor_04 == 4) {
            panel_record_set_animation_state(record, 0x0A, 4);
        } else {
            panel_record_set_animation_state(record, 0x0F, 4);
        }

        record = *(u8 **)(((u8 **)(menu_screen_table + 0x1C0))[state->selected_14] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034B200, lbl_8034B204);
        panel_record_set_animation_state(record, 0x0F, 4);
    }

    for (i = 0; i < (s8)global[0x0C]; i++) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x10 + (state->base_44 + (i * 5 + 6)) * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B200, (f32)(i * 0x40 + 0x3D));
        panel_record_set_animation_state(record, 0x0F, (u16)i);
    }

    if (party_status_always_true() == 1) {
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x24) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B218, lbl_8034B214);
        if (state->cursor_04 == 5) {
            panel_record_set_animation_state(record, 0x0A, 5);
        } else {
            panel_record_set_animation_state(record, 0x0F, 5);
        }
    }
}
