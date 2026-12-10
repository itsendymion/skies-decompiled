typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXTevRegID {
    GX_TEVPREV,
    GX_TEVREG0,
    GX_TEVREG1,
    GX_TEVREG2
} GXTevRegID;

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

typedef union PPCWGPipe {
    u8 u8;
    u32 u32;
} PPCWGPipe;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

extern GXData *gx;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | \
                ((u32)(value) << (shift)); \
    } while (0)

#define GX_WRITE_BP_REG(value) \
    do { \
        GXWGFifo.u8 = 0x61; \
        GXWGFifo.u32 = (value); \
        (void)0; \
    } while (0)

void fn_80251290(GXTevRegID id, GXColor color) {
    u32 reg_ra;
    u32 reg_bg;

    reg_ra = 0;
    SET_REG_FIELD(reg_ra, 11, 0, color.r);
    SET_REG_FIELD(reg_ra, 11, 12, color.a);
    SET_REG_FIELD(reg_ra, 8, 24, 224 + id * 2);

    reg_bg = 0;
    SET_REG_FIELD(reg_bg, 11, 0, color.b);
    SET_REG_FIELD(reg_bg, 11, 12, color.g);
    SET_REG_FIELD(reg_bg, 8, 24, 225 + id * 2);

    GX_WRITE_BP_REG(reg_ra);
    GX_WRITE_BP_REG(reg_bg);
    GX_WRITE_BP_REG(reg_bg);
    GX_WRITE_BP_REG(reg_bg);
    gx->bp_sent = 0;
}
