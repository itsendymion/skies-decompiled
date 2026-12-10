extern char fade_layer_request[];

/* Sets the current fade layer's packed ARGB colour (+0x10); the
 * argument is a colour word despite the pointer type. */
void fade_layer_set_colour(void *arg0) {
    *(void **)(fade_layer_request + 0x10) = arg0;
}
