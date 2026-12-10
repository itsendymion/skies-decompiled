extern unsigned char *ship_name_caption;

/* Requests shutdown of the ship_name_caption name caption task (state 2). */
void ship_name_caption_request_shutdown(void) {
    ship_name_caption[0x19] = 2;
}
