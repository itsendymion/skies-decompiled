typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ScreenFilterSetBuffersExtent {
    u8 pad_00[0x28];
    f32 width;
    f32 height;
} ScreenFilterSetBuffersExtent;

extern ScreenFilterSetBuffersExtent projection_state;
extern u32 screen_filter_second_texture[];
extern u32 screen_filter_first_texture[];
extern void *screen_filter_first_buffer;
extern void *screen_filter_second_buffer;
extern u32 screen_filter_copy_format;

extern void fn_8024FDD0(void *object, void *image, u16 width, u16 height, u32 format, u32 wrap_s,
                        u32 wrap_t, u8 mipmap);
extern void fn_80250228(void *object, u32 *minimum_filter, u32 *magnification_filter,
                        f32 *minimum_level, f32 *maximum_level, f32 *level_bias, u8 *bias_clamp,
                        u8 *edge_level, u32 *maximum_anisotropy);
extern void fn_8025008C(void *object, u32 minimum_filter, u32 magnification_filter,
                        f32 minimum_level, f32 maximum_level, f32 level_bias, u8 bias_clamp,
                        u8 edge_level, u32 maximum_anisotropy);

/* Record the two frame-copy buffers and format, then initialise both texture objects
   with nearest (0) min/mag filtering over the viewport extent. */
void screen_filter_set_buffers(void *image, void *second_image, u32 format)
{
    u32 minimum_filter;
    u32 magnification_filter;
    f32 minimum_level;
    f32 maximum_level;
    f32 level_bias;
    u32 maximum_anisotropy;
    u8 bias_clamp;
    u8 edge_level;

    screen_filter_first_buffer = image;
    screen_filter_second_buffer = second_image;
    screen_filter_copy_format = format;
    fn_8024FDD0(screen_filter_second_texture, second_image, projection_state.width, projection_state.height, 1, 0, 0, 0);
    fn_80250228(screen_filter_second_texture, &minimum_filter, &magnification_filter, &minimum_level,
                &maximum_level, &level_bias, &bias_clamp, &edge_level, &maximum_anisotropy);
    minimum_filter = 0;
    magnification_filter = 0;
    fn_8025008C(screen_filter_second_texture, minimum_filter, magnification_filter, minimum_level, maximum_level,
                level_bias, bias_clamp, edge_level, maximum_anisotropy);
    fn_8024FDD0(screen_filter_first_texture, screen_filter_first_buffer, projection_state.width, projection_state.height,
                screen_filter_copy_format, 0, 0, 0);
    fn_80250228(screen_filter_first_texture, &minimum_filter, &magnification_filter, &minimum_level,
                &maximum_level, &level_bias, &bias_clamp, &edge_level, &maximum_anisotropy);
    minimum_filter = 0;
    magnification_filter = 0;
    fn_8025008C(screen_filter_first_texture, minimum_filter, magnification_filter, minimum_level, maximum_level,
                level_bias, bias_clamp, edge_level, maximum_anisotropy);
}
