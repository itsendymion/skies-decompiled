typedef unsigned short u16;

extern char fade_layer_request[];

/* Sets the current fade layer's target id (+0x28) unless it is 0xFFFF
 * (the script "unset" sentinel 0x7FFFFFFF truncates to 0xFFFF). */
void fade_layer_set_target_id(u16 value) {
    if (value != 0xffff) {
        *(u16 *)(fade_layer_request + 0x28) = value;
    }
}
