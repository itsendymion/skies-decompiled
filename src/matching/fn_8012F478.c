extern unsigned char *ship_name_caption;

/* Sets the name caption's hidden flag (payload +0) when the task exists. */
void ship_name_caption_set_hidden(int arg0) {
    unsigned char *outer = ship_name_caption;
    if (outer != 0) {
        unsigned char *inner = *(unsigned char **)(outer + 0x24);
        inner[0] = arg0;
    }
}
