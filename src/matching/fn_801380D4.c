/* Command-page enter handler, ship_command_page_handlers[7]: reset the page step byte
   +1 and return 2. */
int ship_command_page_enter_7(unsigned char *arg0) {
    arg0[1] = 0;
    return 2;
}
