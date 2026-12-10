typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

typedef struct OSFatalParam {
    GXColor foreground;
    GXColor background;
    const char *message;
} OSFatalParam;

typedef struct OSFontHeader {
    u8 pad_00[0x0E];
    u16 leading;
} OSFontHeader;

extern OSFatalParam lbl_80317278;
__declspec(section ".sdata") extern const char lbl_80346880[];

extern void OSEnableInterrupts(void);
extern void OSDisableInterrupts(void);
extern u32 strlen(const char *text);
extern void *fn_80232B64(u32 size, u32 alignment);
extern void *fn_8025C768(void *destination, const void *source, u32 size);
extern u16 fn_80234E58(void);
extern void *OSGetArenaLo(void);
extern void fn_80234F3C(OSFontHeader *font, void *temporary);
extern void fn_8023F614(void *framebuffer);
extern void fn_80234348(u16 width, u16 height);
extern void fn_8023F4E4(void);
extern u32 fn_8023F704(void);
extern void fn_80233F6C(void *framebuffer, u16 width, u16 height,
                        GXColor color, s32 x, s32 y, s32 leading,
                        const char *text);
extern void DCFlushRange(void *address, u32 length);
extern void fn_8023F688(s32 black);
extern void OSReport(const char *format, ...);
extern void PPCHalt(void);

static inline GXColor RGBToYUV(GXColor rgb)
{
    f32 y;
    f32 cb;
    f32 cr;
    GXColor yuv;

    y = 0.5F +
        (16.0F +
         (0.098F * (f32)rgb.b +
          (0.257F * (f32)rgb.r + 0.504F * (f32)rgb.g)));
    cb = 0.5F +
         (128.0F +
          (0.439F * (f32)rgb.b +
           (-0.148F * (f32)rgb.r - 0.291F * (f32)rgb.g)));
    cr = 0.5F +
         (128.0F +
          ((0.439F * (f32)rgb.r - 0.368F * (f32)rgb.g) -
           0.071F * (f32)rgb.b));

    yuv.r = y > 235.0F ? 235.0F : y < 16.0F ? 16.0F : y;
    yuv.g = cb > 240.0F ? 240.0F : cb < 16.0F ? 16.0F : cb;
    yuv.b = cr > 240.0F ? 240.0F : cr < 16.0F ? 16.0F : cr;
    yuv.a = 0;
    return yuv;
}

static inline void ClearScreen(void *framebuffer, u16 width, u16 height,
                               GXColor yuv)
{
    s32 row;
    s32 column;
    u8 *pixel;

    pixel = framebuffer;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column += 2) {
            *pixel++ = yuv.r;
            *pixel++ = yuv.g;
            *pixel++ = yuv.r;
            *pixel++ = yuv.b;
        }
    }
}

void fn_80234540(void)
{
    u32 count;
    OSFontHeader *font;
    void *framebuffer;
    u32 length;
    OSFatalParam *fatal;

    OSEnableInterrupts();
    fatal = &lbl_80317278;
    length = strlen(fatal->message) + 1;
    fatal->message = fn_8025C768(fn_80232B64(length, 32),
                                 fatal->message, length);

    if (fn_80234E58() == 1) {
        font = fn_80232B64(0x90EE4, 32);
    } else {
        font = fn_80232B64(0x10120, 32);
    }
    fn_80234F3C(font, OSGetArenaLo());

    framebuffer = fn_80232B64(0x96000, 32);
    ClearScreen(framebuffer, 640, 480, RGBToYUV(fatal->background));
    fn_8023F614(framebuffer);
    fn_80234348(640, 480);
    fn_8023F4E4();

    count = fn_8023F704();
    do {
    } while ((s32)(fn_8023F704() - count) < 2);

    fn_80233F6C(framebuffer, 640, 480, RGBToYUV(fatal->foreground),
                48, 100, font->leading, fatal->message);
    DCFlushRange(framebuffer, 0x96000);
    fn_8023F688(0);
    fn_8023F4E4();

    count = fn_8023F704();
    do {
    } while ((s32)(fn_8023F704() - count) < 1);

    OSDisableInterrupts();
    OSReport(lbl_80346880, fatal->message);
    PPCHalt();
}
