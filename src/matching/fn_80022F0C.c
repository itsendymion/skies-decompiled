extern unsigned char *battle_status_text_task_ptr;

/* Requests release (state 2) of the party status text task battle_status_panel_task. */
void battle_status_text_request_release(void) {
    /* +0x19: task state */
    battle_status_text_task_ptr[0x19] = 2;
}
