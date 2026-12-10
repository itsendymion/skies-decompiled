extern unsigned char *battle_wheel_menu_task_ptr;

/* Requests release (phase 5) of the seven-option wheel menu task battle_wheel_menu_task. */
void battle_wheel_menu_request_release(void) {
    /* +0x19: task phase; 5 frees the texts, 2 is the confirmation wait */
    battle_wheel_menu_task_ptr[0x19] = 5;
}
