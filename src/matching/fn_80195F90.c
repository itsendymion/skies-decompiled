typedef signed int s32;

extern s32 player_control_locked;

/* Field-menu screen handler 0 (field_menu_screen_handlers[0]): sets shared flag
 * player_control_locked.
 */
void field_menu_screen_handler0(void) {
    player_control_locked = 1;
}
