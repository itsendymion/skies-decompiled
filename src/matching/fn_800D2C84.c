extern unsigned char fade_layer_request[];

/* Sets the current fade layer's enabled byte (+0x02). */
void fade_layer_set_enabled(int arg0) {
    fade_layer_request[2] = arg0;
}
