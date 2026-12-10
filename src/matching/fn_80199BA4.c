/* Stores a byte at record +0x40. */
void panel_record_set_dimming(unsigned char *arg0, unsigned char arg1) {
    arg0[0x40] = arg1;
}
