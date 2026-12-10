typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXCompare {
    GX_NEVER,
    GX_LESS,
    GX_EQUAL,
    GX_LEQUAL,
    GX_GREATER,
    GX_NEQUAL,
    GX_GEQUAL,
    GX_ALWAYS
} GXCompare;

typedef enum GXAlphaOp {
    GX_AOP_AND,
    GX_AOP_OR,
    GX_AOP_XOR,
    GX_AOP_XNOR
} GXAlphaOp;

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

void fn_802514C8(
    GXCompare comparison_0,
    u8 reference_0,
    GXAlphaOp operation,
    GXCompare comparison_1,
    u8 reference_1
) {
    u32 register_value = 0;

    SET_REG_FIELD(register_value, 8, 0, reference_0);
    SET_REG_FIELD(register_value, 8, 24, 0xF3);
    SET_REG_FIELD(register_value, 8, 8, reference_1);
    SET_REG_FIELD(register_value, 3, 16, comparison_0);
    SET_REG_FIELD(register_value, 3, 19, comparison_1);
    SET_REG_FIELD(register_value, 2, 22, operation);

    GX_WRITE_BP_REG(register_value);
    gx->bp_sent = 0;
}
