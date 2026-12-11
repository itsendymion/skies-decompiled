typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct TextDrawQueuedCharacterInput {
    f32 x;
    f32 y;
    f32 scale;
} TextDrawQueuedCharacterInput;

typedef struct TextDrawQueuedCharacterGlyph {
    char data[0x120];
} TextDrawQueuedCharacterGlyph;

typedef struct TextDrawQueuedCharacterVertex {
    f32 x;
    f32 y;
    f32 s;
    f32 t;
} TextDrawQueuedCharacterVertex;

extern s32 font_loader_state;
extern s32 text_glyph_ring_slot;
extern TextDrawQueuedCharacterGlyph *glyph_ring;
extern TextDrawQueuedCharacterVertex text_character_quad[];
extern char text_glyph_texture_object[];
extern u32 text_tev_colour1;
extern u32 text_tev_colour2;
extern const f32 lbl_8034BF84;
extern const f32 lbl_8034BF8C;
extern const f32 lbl_8034BF90;
extern const f32 lbl_8034BF94;

extern f32 screen_depth_map_range(f32 value);
extern void text_place_character_quad(
    s32 mode,
    s32 code,
    const TextDrawQueuedCharacterInput *input,
    TextDrawQueuedCharacterVertex *vertices,
    f32 *arg4,
    f32 *arg5,
    f32 width,
    f32 height
);
extern void text_expand_glyph(TextDrawQueuedCharacterGlyph *destination, TextDrawQueuedCharacterGlyph *source);
extern TextDrawQueuedCharacterGlyph *text_find_glyph(s32 code, s32 *fallback);
extern void fn_80235270(
    u8 *code,
    TextDrawQueuedCharacterGlyph *destination,
    s32 arg2,
    s32 arg3,
    s32 *width
);

extern void *memcpy(void *destination, const void *source, u32 count);
extern void *memset(void *destination, int value, u32 count);

extern void fn_8024FDD0(
    void *object,
    void *image,
    u16 width,
    u16 height,
    s32 format,
    s32 wrap_s,
    s32 wrap_t,
    u8 mipmap
);
extern void fn_802504A4(void *object, s32 texture_map);
extern void fn_80232E94(void *address, u32 count);
extern void fn_8024FA9C(s32 arg0);
extern void fn_8024DD6C(s32 arg0);
extern void fn_80251778(s32 arg0);
extern void fn_80250F74(s32 arg0);
extern void fn_8024DA9C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void fn_802515A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_802513DC(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80251138(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_802511C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void fn_8025117C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80251228(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void fn_8024FAE0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void fn_80251290(s32 arg0, u32 *value);
extern void fn_8024E478(u8 arg0, u8 arg1, u16 count);

static inline void write_position(f32 x, f32 y, f32 z) {
    volatile f32 *fifo = (volatile f32 *)0xCC008000;
    *fifo = x;
    *fifo = y;
    *fifo = z;
}

static inline void write_uv(f32 s, f32 t) {
    volatile f32 *fifo = (volatile f32 *)0xCC008000;
    *fifo = s;
    *fifo = t;
}

void text_draw_queued_character(s32 code, const TextDrawQueuedCharacterInput *input, f32 *arg2, f32 *arg3) {
    f32 z;
    TextDrawQueuedCharacterVertex *vertices;
    TextDrawQueuedCharacterGlyph *destination;
    s32 fallback;

    z = screen_depth_map_range(input->scale);
    destination = glyph_ring + text_glyph_ring_slot;

    if (font_loader_state >= 3) {
        f32 one = lbl_8034BF8C;

        text_place_character_quad(0, code, input, text_character_quad, arg2, arg3, one, one);
        {
            TextDrawQueuedCharacterGlyph *glyph = text_find_glyph(code, &fallback);

            if (glyph == 0) {
                return;
            }
            if (fallback != 0) {
                text_expand_glyph(destination, glyph);
            } else {
                memcpy(destination, glyph, 0x120);
            }
        }
    } else {
        u16 glyph_code;
        u8 code_buffer[3];
        s32 width;
        f32 glyph_width;

        if (((u32)code & 0xFFFF) < 0x80) {
            code_buffer[0] = (u8)code;
            code_buffer[1] = 0;
        } else {
            glyph_code = (u16)code;
            *(u16 *)code_buffer = glyph_code;
        }
        code_buffer[2] = 0;

        memset(destination, 0, 0x120);
        fn_80235270(code_buffer, destination, 0, 6, &width);
        glyph_width = (f32)width;
        text_place_character_quad(1, code, input, text_character_quad, arg2, arg3, glyph_width, lbl_8034BF8C);
    }

    fn_8024FDD0(text_glyph_texture_object, destination, 0x18, 0x18, 0, 0, 0, 0);
    fn_802504A4(text_glyph_texture_object, 7);
    fn_80232E94(destination, 0x120);
    fn_8024FA9C(0);
    fn_8024DD6C(1);
    fn_80251778(1);
    fn_80250F74(0);
    fn_8024DA9C(0, 1, 4, 0x3C, 0, 0x7D);
    fn_802515A0(0, 0, 7, 0xFF);
    fn_802513DC(0, 0, 0);
    fn_80251138(0, 0xF, 2, 8, 4);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_8025117C(0, 7, 1, 4, 2);
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_8024FAE0(4, 0, 0, 0, 0, 2, 2);
    {
        u32 color0;
        u32 color1;

        color0 = text_tev_colour1;
        fn_80251290(1, &color0);
        color1 = text_tev_colour2;
        fn_80251290(2, &color1);
    }
    vertices = text_character_quad;
    fn_8024E478(0x80, 7, 4);

    {
        f32 cursor;

        for (cursor = lbl_8034BF84; cursor < lbl_8034BF94; cursor += lbl_8034BF90) {
            write_position(vertices->x, vertices->y, z);
            write_uv(vertices->s, vertices->t);
            vertices++;
        }
    }

    text_glyph_ring_slot++;
    text_glyph_ring_slot &= 0x1FF;
}
