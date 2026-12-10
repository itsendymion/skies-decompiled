/* Stores a float at record +0x34. */
void panel_record_set_brightness(float *arg0, float arg1) {
    arg0[13] = arg1;
}
