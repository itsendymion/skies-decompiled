extern char fade_layer_request[];

/* Sets the current fade layer's float_18 and float_20. */
void fade_layer_set_floats(float arg0, float arg1) {
    *(float *)(fade_layer_request + 0x18) = arg0;
    *(float *)(fade_layer_request + 0x20) = arg1;
}
