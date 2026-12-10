typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef struct GXColor { u8 r,g,b,a; } GXColor;
typedef union LightSlot { u32 word; s32 integer; float real; GXColor color; } LightSlot;
typedef struct GXLight { u8 bytes[64]; } GXLight;
extern LightSlot light_bank1[208];
extern GXLight light_bank1_objects[8];
extern void fn_8024F9A8(s32,GXColor);
extern void fn_8024F8B4(s32,GXColor);
extern void fn_8024F82C(GXLight *,GXColor);
extern void fn_8024F74C(GXLight *,float,float,float);
extern void fn_8024F67C(GXLight *,float,float,s32);
extern void fn_8024F4EC(GXLight *,float,u32);
extern void fn_8024F838(GXLight *,u32);
void chunk_gpu_load_material_bank1(u32 flags, s32 unused1, const GXColor *ambient, s32 unused2, const GXColor *material)
{
    GXColor ambientColor;
    GXColor materialColor;
    LightSlot *state;
    GXLight *light;
    s32 i;
    switch (flags & 0xF) {
    case 1:
        materialColor.a = material->a;
        materialColor.r = material->r;
        materialColor.g = material->g;
        materialColor.b = material->b;
        fn_8024F9A8(4,materialColor);
        break;
    case 2:
        materialColor.a = material->a;
        materialColor.r = 255;
        materialColor.g = 255;
        materialColor.b = 255;
        fn_8024F9A8(4,materialColor);
        break;
    case 4: default: break;
    }
    switch (flags & 0xF00) {
    case 0x100:
        ambientColor.r = ambient->r;
        ambientColor.g = ambient->g;
        ambientColor.b = ambient->b;
        ambientColor.a = ambient->a;
        break;
    case 0x300:
        ambientColor.r = 0;
        ambientColor.g = 0;
        ambientColor.b = 0;
        ambientColor.a = 255;
        break;
    case 0x200:
    default:
        ambientColor.r = ((u32)ambient->r * light_bank1[207].color.r) >> 8;
        ambientColor.g = ((u32)ambient->g * light_bank1[207].color.g) >> 8;
        ambientColor.b = ((u32)ambient->b * light_bank1[207].color.b) >> 8;
        ambientColor.a = 255;
        break;
    }
    fn_8024F8B4(4,ambientColor);
    if (light_bank1[0].integer != 0) {
        light_bank1[0].integer = 0;
        for (i = 0; i < 8; i++) {
            state = &light_bank1[i * 24];
            light = &light_bank1_objects[i];
            if (state[3].integer != 0) {
                fn_8024F82C(light,state[18].color);
                fn_8024F74C(light,state[12].real,state[13].real,state[14].real);
                fn_8024F67C(light,state[20].real,state[22].real,state[23].integer);
                fn_8024F4EC(light,state[24].real,state[25].word);
                fn_8024F838(light,state[3].word);
            }
        }
    }
}
