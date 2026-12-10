typedef float f32;

extern f32 text_style[];

/* Returns the text template depth value (+0x0C). */
f32 text_style_get_depth(void) {
    return text_style[3];
}
