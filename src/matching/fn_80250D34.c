typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef u8 GXBool;

typedef enum GXTevStageID {
    GX_TEVSTAGE0
} GXTevStageID;

typedef enum GXIndTexStageID {
    GX_INDTEXSTAGE0
} GXIndTexStageID;

typedef enum GXIndTexFormat {
    GX_ITF_8
} GXIndTexFormat;

typedef enum GXIndTexBiasSel {
    GX_ITB_NONE
} GXIndTexBiasSel;

typedef enum GXIndTexMtxID {
    GX_ITM_OFF
} GXIndTexMtxID;

typedef enum GXIndTexWrap {
    GX_ITW_OFF
} GXIndTexWrap;

typedef enum GXIndTexAlphaSel {
    GX_ITBA_OFF
} GXIndTexAlphaSel;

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

void fn_80250D34(
    GXTevStageID tev_stage,
    GXIndTexStageID indirect_stage,
    GXIndTexFormat format,
    GXIndTexBiasSel bias,
    GXIndTexMtxID matrix,
    GXIndTexWrap wrap_s,
    GXIndTexWrap wrap_t,
    GXBool add_previous,
    GXBool unmodified_lod,
    GXIndTexAlphaSel alpha
) {
    u32 register_value = 0;

    SET_REG_FIELD(register_value, 2, 0, indirect_stage);
    SET_REG_FIELD(register_value, 2, 2, format);
    SET_REG_FIELD(register_value, 3, 4, bias);
    SET_REG_FIELD(register_value, 2, 7, alpha);
    SET_REG_FIELD(register_value, 4, 9, matrix);
    SET_REG_FIELD(register_value, 3, 13, wrap_s);
    SET_REG_FIELD(register_value, 3, 16, wrap_t);
    SET_REG_FIELD(register_value, 1, 19, unmodified_lod);
    SET_REG_FIELD(register_value, 1, 20, add_previous);
    SET_REG_FIELD(register_value, 8, 24, tev_stage + 16);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = register_value;
    gx->bp_sent = 0;
}
