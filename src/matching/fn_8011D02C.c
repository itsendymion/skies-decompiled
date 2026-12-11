typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScreenFx1CaptureTexture {
    u32 flags_00;
    u8 pad_04[8];
    s16 width_0C;
    s16 height_0E;
    u8 pad_10[0x14];
    u16 *pixels_24;
} ScreenFx1CaptureTexture;

extern void fn_8024E228(u16 x, u16 y, u32 *out);

static inline s32 halve(s32 c)
{
    return c >> 1;
}

static inline u32 convert_pixel(u32 pixel)
{
    s32 green;
    u16 red7;
    u16 green7;
    u32 blue7;
    u32 alpha7;
    u32 value;
    red7 = halve((pixel >> 16) & 0xFF);
    blue7 = (pixel >> 1) & 0x7F;
    alpha7 = pixel >> 25;
    green = halve((pixel >> 8) & 0xFF);
    green7 = green;
    value = ((red7 << 4) & 0x700) | (green & 0xF0) | ((pixel >> 5) & 7) | ((pixel >> 18) & 0x3000);
    if (alpha7 >= 0xE0) {
        value = ((red7 << 7) & 0x7C00) | ((green7 << 2) & 0x3E0) | ((blue7 >> 3) & 0x1F) | 0x8000;
    }
    return value;
}

void screen_fx1_capture(ScreenFx1CaptureTexture *texture)
{
    s32 row;
    s32 col;
    u16 *dst;
    s32 width;
    s32 height;
    f32 x;
    f32 step_x;
    f32 step_y;
    f32 y;
    s32 colour;

    height = texture->height_0E;
    width = texture->width_0C;
    step_x = 640.0f / (f32)width;
    step_y = 480.0f / (f32)height;
    dst = texture->pixels_24;
    y = (f32)(0.5 * step_y);

    if (texture->flags_00 & 8) {
        for (row = 0; row < height; row++) {
            x = (f32)(0.5 * step_x);
            for (col = 0; col < width; col++) {
                u16 grey = (((colour >> 10) & 0x1F) + ((colour >> 5) & 0x1F) + (colour & 0x1F)) / 3;
                *dst++ = 0x8000 | (grey << 10) | (grey << 5) | grey;
                x += step_x;
            }
            y += step_y;
        }
        return;
    } else {
        for (row = 0; row < height; row++) {
            x = (f32)(0.5 * step_x);
            for (col = 0; col < width; col++, dst++) {
                u32 pixel;
                u32 value;
                fn_8024E228(x, y, &pixel);
                value = convert_pixel(pixel);
                x += step_x;

                *dst = value;
            }
            y += step_y;
        }
    }
}
