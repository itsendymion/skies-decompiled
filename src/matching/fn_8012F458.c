extern unsigned char *ship_name_caption;

/* Sets the name caption's side byte (payload +2), which picks the caption's
 * y position in ship_name_caption_task. */
void ship_name_caption_set_side(int arg0) {
    unsigned char *inner = *(unsigned char **)(ship_name_caption + 0x24);
    inner[2] = arg0;
}
