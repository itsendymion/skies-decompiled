extern char fade_layer_request[];

/* Sets the current fade layer's s16 level (+0x04). */
void fade_layer_set_level(signed char arg0) {
    *(short *)(fade_layer_request + 4) = arg0;
}
