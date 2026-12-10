extern unsigned char fade_layer_request[];

/* Sets the current fade layer's mode byte (+0x01); 1 after a tween start. */
void fade_layer_set_mode(int arg0) {
    fade_layer_request[1] = arg0;
}
