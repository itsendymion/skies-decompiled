typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} GXColor;

typedef struct GXData {
    u16 vertexCountNot;
    u16 bpSentNot;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
             ((u32)(value) << (shift)))

void fn_8024EEE8(GXColor clear_color, u32 clear_depth)
{
    u32 register_value;

    register_value = 0;
    SET_REG_FIELD(register_value, 8, 0, clear_color.red);
    SET_REG_FIELD(register_value, 8, 8, clear_color.alpha);
    SET_REG_FIELD(register_value, 8, 24, 0x4F);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;

    register_value = 0;
    SET_REG_FIELD(register_value, 8, 0, clear_color.blue);
    SET_REG_FIELD(register_value, 8, 8, clear_color.green);
    SET_REG_FIELD(register_value, 8, 24, 0x50);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;

    register_value = 0;
    SET_REG_FIELD(register_value, 24, 0, clear_depth);
    SET_REG_FIELD(register_value, 8, 24, 0x51);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;

    gx->bpSentNot = 0;
}
