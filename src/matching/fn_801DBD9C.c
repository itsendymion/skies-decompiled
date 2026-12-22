extern const float lbl_8034BEAC;
extern const float lbl_8034BEB0;
extern const float lbl_8034BEB4;
extern const float text_draw_depth;
extern const float projection_2d_near;
extern const char depth_range_message[];

extern void debug_print_compiled_out(const char *format, ...);

float screen_depth_map_range(float value)
{
    if (value > lbl_8034BEAC) {
        value = lbl_8034BEAC;
    }

    if (value < lbl_8034BEB0) {
        debug_print_compiled_out(depth_range_message, value);
    }

    return text_draw_depth -
           ((lbl_8034BEB4 + value) / lbl_8034BEB0) *
               (text_draw_depth - projection_2d_near);
}
