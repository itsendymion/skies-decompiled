typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GXData {
    u16 vertex_count;
    u16 bp_sent;
} GXData;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
} PPCWGPipe;

extern GXData *gx;
volatile PPCWGPipe GXWGFifo : 0xCC008000;

#define SET_REG_FIELD(reg, size, shift, value) \
    do {                                       \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) \
              | ((u32)(value) << (shift));     \
    } while (0)

void fn_80252444(u32 x_offset, u32 y_offset) {
    u32 register_value = 0;

    SET_REG_FIELD(register_value, 10, 0, (x_offset + 342) >> 1);
    SET_REG_FIELD(register_value, 10, 10, (y_offset + 342) >> 1);
    SET_REG_FIELD(register_value, 8, 24, 0x59);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;
    gx->bp_sent = 0;
}
