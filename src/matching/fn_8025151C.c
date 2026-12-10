typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef enum GXZTexOp {
    GX_ZT_DISABLE
} GXZTexOp;

typedef enum GXTexFmt {
    GX_TF_Z8 = 0x11,
    GX_TF_Z16 = 0x13,
    GX_TF_Z24X8 = 0x16
} GXTexFmt;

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

void fn_8025151C(GXZTexOp operation, GXTexFmt format, u32 bias) {
    u32 environment_0;
    u32 environment_1;
    u32 type;

    environment_0 = 0;
    SET_REG_FIELD(environment_0, 24, 0, bias);
    SET_REG_FIELD(environment_0, 8, 24, 0xF4);

    environment_1 = 0;
    switch (format) {
    case GX_TF_Z8:
        type = 0;
        break;
    case GX_TF_Z16:
        type = 1;
        break;
    case GX_TF_Z24X8:
        type = 2;
        break;
    default:
        type = 2;
        break;
    }
    SET_REG_FIELD(environment_1, 2, 0, type);
    SET_REG_FIELD(environment_1, 2, 2, operation);
    SET_REG_FIELD(environment_1, 8, 24, 0xF5);

    GX_WRITE_BP_REG(environment_0);
    GX_WRITE_BP_REG(environment_1);
    gx->bp_sent = 0;
}
