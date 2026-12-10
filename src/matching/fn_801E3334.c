typedef float f32;

extern f32 text_style[];

/*
 * Sets the text template depth value (+0x0C), which the text renderer maps
 * through screen_depth_map_range; callers save/restore it with text_style_get_depth.
 */
void text_style_set_depth(f32 arg0) {
    text_style[3] = arg0;
}
