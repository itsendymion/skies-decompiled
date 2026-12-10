typedef float f32;

extern f32 text_style[];

/*
 * Sets the text template's two scale floats (+0x10, +0x14; default 1.0f)
 * used by records queued afterwards.
 */
void text_style_set_scales(f32 arg0, f32 arg1) {
    text_style[4] = arg0;
    text_style[5] = arg1;
}
