typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800470F0Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn800470F0Vec3;

typedef struct Fn800470F0Color {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Fn800470F0Color;

typedef struct Fn800470F0Texcoord {
    s16 u;
    s16 v;
} Fn800470F0Texcoord;

typedef struct Fn800470F0Input {
    u8 pad_00[4];
    Fn800470F0Vec3 positions[4];
    s16 index_34;
    u8 pad_36[2];
    u32 field_38;
    Fn800470F0Color colors[4];
    Fn800470F0Texcoord texcoords[4];
    void *resource;
} Fn800470F0Input;

typedef struct Fn800470F0Object {
    u8 pad_00[0x6C];
    Fn800470F0Color colors_6C[4];
    u8 pad_7C[4];
    u32 field_80;
} Fn800470F0Object;

extern const f32 lbl_803486A4;

extern void battle_render_set_blend_from_flags(u32 arg);
extern void battle_draw_quad_record(Fn800470F0Input *input);

void battle_draw_faded_quad(Fn800470F0Object *object, Fn800470F0Vec3 *position, void *resource, Fn800470F0Texcoord *texcoords, f32 fade, Fn800470F0Vec3 *scales)
{
    Fn800470F0Input input;
    s16 i;
    s16 offset;
    s16 red;

    input.field_38 = 0;
    input.index_34 = 0;
    input.resource = resource;
    offset = (s16)(lbl_803486A4 * fade);
    for (i = 0; i < 4; i++) {
        Fn800470F0Vec3 *scale = &scales[i];
        Fn800470F0Vec3 *out = &input.positions[i];
        Fn800470F0Texcoord *uv = &input.texcoords[i];
        Fn800470F0Texcoord *in = &texcoords[i];

        out->x = position->x * scale->x;
        out->y = position->y * scale->y;
        out->z = position->z * scale->z;
        red = object->colors_6C[i].red + offset;
        if (red < 0) {
            red = 0;
        }
        if (red > 255) {
            red = 255;
        }
        if (red > object->colors_6C[i].red) {
            red = object->colors_6C[i].red;
        }
        input.colors[i].red = red;
        input.colors[i].green = object->colors_6C[i].green;
        input.colors[i].blue = object->colors_6C[i].blue;
        input.colors[i].alpha = object->colors_6C[i].alpha;
        uv->u = in->u;
        uv->v = in->v;
    }
    battle_render_set_blend_from_flags(object->field_80);
    battle_draw_quad_record(&input);
}
