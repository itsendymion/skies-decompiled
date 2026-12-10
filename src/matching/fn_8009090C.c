typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8009090CVec {
    f32 x;
    f32 y;
    f32 z;
} Fn8009090CVec;

typedef struct Fn8009090CTexCoord {
    u16 s;
    u16 t;
} Fn8009090CTexCoord;

typedef struct Fn8009090CQuad {
    u32 field_00;
    Fn8009090CVec positions_04[4];
    u32 colors_34[4];
    Fn8009090CTexCoord coords_44[4];
    Fn8009090CVec *positions_54;
    u32 *colors_58;
    Fn8009090CTexCoord *coords_5c;
    s32 count_60;
    u32 pad_64[3];
    s32 field_70;
    s32 field_74;
    s32 field_78;
    f32 field_7c;
    f32 field_80;
    f32 field_84;
} Fn8009090CQuad;

void effect_quad_init(Fn8009090CQuad *quad) {
    quad->field_70 = 0;
    quad->field_74 = 0;
    quad->field_78 = 0;
    quad->field_7c = 1.0f;
    quad->field_80 = 1.0f;
    quad->field_84 = 1.0f;
    quad->positions_54 = quad->positions_04;
    quad->colors_58 = quad->colors_34;
    quad->coords_5c = quad->coords_44;
    quad->count_60 = 4;
    quad->positions_54[0].x = -1.0f;
    quad->positions_54[0].y = -1.0f;
    quad->positions_54[1].x = 1.0f;
    quad->positions_54[1].y = -1.0f;
    quad->positions_54[2].x = 1.0f;
    quad->positions_54[2].y = 1.0f;
    quad->positions_54[3].x = -1.0f;
    quad->positions_54[3].y = 1.0f;
    quad->coords_5c[0].s = 0;
    quad->coords_5c[0].t = 0;
    quad->coords_5c[1].s = 0x100;
    quad->coords_5c[1].t = 0;
    quad->coords_5c[2].s = 0x100;
    quad->coords_5c[2].t = 0x100;
    quad->coords_5c[3].s = 0;
    quad->coords_5c[3].t = 0x100;
    quad->positions_54[0].z = 0.0f;
    quad->colors_58[0] = 0xFFFFFFFF;
    quad->positions_54[1].z = 0.0f;
    quad->colors_58[1] = 0xFFFFFFFF;
    quad->positions_54[2].z = 0.0f;
    quad->colors_58[2] = 0xFFFFFFFF;
    quad->positions_54[3].z = 0.0f;
    quad->colors_58[3] = 0xFFFFFFFF;
}
