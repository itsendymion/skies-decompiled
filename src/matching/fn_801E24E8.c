typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct Fn801E24E8Input {
    f32 x;
    f32 y;
} Fn801E24E8Input;

typedef struct Fn801E24E8Vertex {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Fn801E24E8Vertex;

typedef struct Fn801E24E8Quad {
    Fn801E24E8Vertex first;
    Fn801E24E8Vertex second;
    Fn801E24E8Vertex third;
    Fn801E24E8Vertex fourth;
} Fn801E24E8Quad;

extern const f32 lbl_8034BF84;
extern const f32 lbl_8034BF8C;
extern const f32 lbl_8034BF90;
extern const f32 lbl_8034BFA0;
extern const f32 lbl_8034BFA4;

void text_place_character_quad(s32 mode, s32 glyph, Fn801E24E8Input* input,
                 Fn801E24E8Quad* quad, f32* width, f32* height,
                 f32 glyph_width, f32 glyph_height) {
    f32* tail;
    f32 first_z;

    if (mode == 0 && ((u32)glyph & 0xFFFF) < 0x80) {
        quad->first.x = input->x;
        quad->first.y = input->y;
        if ((((s32)glyph & 0xFFFF) % 2) == 0) {
            first_z = lbl_8034BF84;
        } else {
            first_z = lbl_8034BFA4;
        }
        quad->first.z = first_z;
        tail = &quad->fourth.x;
        quad->first.w = lbl_8034BF84;

        quad->second.x = input->x + lbl_8034BFA0;
        quad->second.y = input->y;
        quad->second.z = lbl_8034BFA4 + quad->first.z;
        quad->second.w = lbl_8034BF84;

        quad->third.x = quad->second.x;
        quad->third.y = input->y + lbl_8034BF8C;
        quad->third.z = quad->second.z;
        quad->third.w = lbl_8034BF90;

        quad->fourth.x = input->x;
        quad->fourth.y = quad->third.y;
        quad->fourth.z = quad->first.z;
        quad->fourth.w = lbl_8034BF90;
    } else {
        f32 texture_height = glyph_width / lbl_8034BF8C;

        quad->first.x = input->x;
        tail = &quad->fourth.x;
        quad->first.y = input->y;
        quad->first.z = lbl_8034BF84;
        quad->first.w = lbl_8034BF84;

        quad->second.x = input->x + glyph_width;
        quad->second.y = input->y;
        quad->second.z = texture_height;
        quad->second.w = lbl_8034BF84;

        quad->third.x = quad->second.x;
        quad->third.y = input->y + glyph_height;
        quad->third.z = texture_height;
        quad->third.w = lbl_8034BF90;

        quad->fourth.x = input->x;
        quad->fourth.y = quad->third.y;
        quad->fourth.z = lbl_8034BF84;
        quad->fourth.w = lbl_8034BF90;
    }

    *width = tail[-4];
    *height = tail[-3];
}
