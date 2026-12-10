extern unsigned char *battle_menu_display_task_ptr;

/* Requests release (state 2) of the category-selection resource task
   battle_menu_display_task. */
void battle_menu_display_request_release(void) {
    /* +0x19: task state */
    battle_menu_display_task_ptr[0x19] = 2;
}
