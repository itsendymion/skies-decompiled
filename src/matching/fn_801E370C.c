extern int font_loader_state;

/*
 * DVD read completion callback: moves the font loader to state 2.
 * The read result is ignored.
 */
void font_read_callback(void) {
    font_loader_state = 2;
}
