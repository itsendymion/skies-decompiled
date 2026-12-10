extern unsigned char fade_layer_request[];

/* Sets the current fade layer's active flag (+0x00). */
void fade_layer_set_active(int arg0) {
    fade_layer_request[0] = arg0;
}
