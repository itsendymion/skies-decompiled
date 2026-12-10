typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern u8 *ship_party_record(void);
extern void ship_command_window_init(s32 row, s32 slot);
extern void ship_party_selection_copy(u8 *buffer, u8 *state);
extern void ship_choice_grid_copy_kinds(u8 *buffer);
extern void ship_grid_panel_set_selected_choice(s8 kind);
extern void ship_grid_panel_set_byte_03(s8 kind);
extern void ship_grid_panel_set_byte_02(s32 mode);
extern void ship_choice_grid_show_or_hide(s32 mode);

void ship_command_menu_open_at_first_free(s32 kind)
{
    u8 buffer[8];
    s32 row;
    s32 free_slot;
    u8 *slots;
    s32 slot;
    u8 *state;

    state = ship_party_record();
    slot = 0;
    slots = ship_party_record();
    if (slots != 0) {
        for (slot = 0; slot < 4; slot++) {
            if ((s8)slots[slot] < 0) {
                break;
            }
        }
    }
    row = slot * 2;
    free_slot = 0;
    slots = ship_party_record();
    if (slots != 0) {
        for (free_slot = 0; free_slot < 4; free_slot++) {
            if ((s8)slots[free_slot] < 0) {
                break;
            }
        }
    }
    ship_command_window_init(row, free_slot);
    if (state != 0) {
        ship_party_selection_copy(buffer, state);
        ship_choice_grid_copy_kinds(buffer);
    }
    ship_grid_panel_set_selected_choice(kind);
    ship_grid_panel_set_byte_03(kind);
    ship_grid_panel_set_byte_02(1);
    ship_choice_grid_show_or_hide(0);
}
