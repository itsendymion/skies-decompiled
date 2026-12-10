typedef unsigned int u32;

extern u32 debug_text_colour;

void debug_text_set_colour(u32 arg0) {
    u32 value = arg0 >> 24;
    value = __rlwimi(value, arg0, 8, 0, 23);
    debug_text_colour = value;
}
