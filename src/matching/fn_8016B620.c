extern unsigned char *altitude_panel_node;

/*
 * Requests close of the slide panel task: state 2 makes altitude_panel_task_step
 * retire it.
 */
void altitude_panel_request_close(void) {
    unsigned char *state = altitude_panel_node;

    if (state != 0) {
        state[0x19] = 2;
    }
}
