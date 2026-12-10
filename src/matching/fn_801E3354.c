typedef signed int s32;

extern s32 text_style[];

/* Sets the text template colour word (+0x00; default 0xFFC0C0C0). */
void text_style_set_colour(s32 arg0) {
    text_style[0] = arg0;
}
