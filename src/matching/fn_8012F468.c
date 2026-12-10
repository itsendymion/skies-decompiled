extern unsigned char *ship_name_caption;

/* Sets the name caption's text pointer (payload +4). */
void ship_name_caption_set_text(int arg0) {
    unsigned int *inner = *(unsigned int **)(ship_name_caption + 0x24);
    inner[1] = arg0;
}
