extern unsigned char *battle_menu_icon_task_ptr;

/* Requests release (state 2) of the menu icon task battle_menu_icon_task. */
void battle_menu_icon_request_release(void) {
    /* +0x19: task state */
    battle_menu_icon_task_ptr[0x19] = 2;
}
